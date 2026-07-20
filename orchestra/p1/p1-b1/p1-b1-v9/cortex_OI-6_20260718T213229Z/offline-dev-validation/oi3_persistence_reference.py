#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass
from fractions import Fraction

from oi1_reference import Lifted, RULE_LOCK_SHA256, Xi, canonical, natural, uleb


SNAPSHOT_MAGIC = b"CORTEX-ORTHAD-SNAPSHOT\x00"
SNAPSHOT_VERSION = 1
BINDING_VERSION = 1
CP12_MAGIC = b"QBLCEL1\x00"
CP12_EXTENSION_MAGIC = b"CORTEX-ORTHAD-CP12-EXT\x00"
CP12_EXTENSION_VERSION = 1
CANONICAL_DOMAIN = b"CORTEX-ORTHAD-LIFTED-STATE\x00"


class DecodeFailure(ValueError):
    pass


@dataclass(frozen=True)
class Binding:
    zone_key: int
    local_commit_id: int
    phase_fingerprint: int
    world_fingerprint: int

    def encode(self) -> bytes:
        return b"".join(
            value.to_bytes(8, "big")
            for value in (
                self.zone_key,
                self.local_commit_id,
                self.phase_fingerprint,
                self.world_fingerprint,
            )
        )


class Cursor:
    def __init__(self, data: bytes):
        self.data = data
        self.position = 0

    def take(self, length: int) -> bytes:
        end = self.position + length
        if length < 0 or end > len(self.data):
            raise DecodeFailure("truncated")
        value = self.data[self.position:end]
        self.position = end
        return value

    def byte(self) -> int:
        return self.take(1)[0]

    def finish(self) -> None:
        if self.position != len(self.data):
            raise DecodeFailure("trailing bytes")

    def uleb(self) -> int:
        value = 0
        shift = 0
        count = 0
        while True:
            byte = self.byte()
            count += 1
            low = byte & 0x7F
            value |= low << shift
            if not byte & 0x80:
                if count > 1 and low == 0:
                    raise DecodeFailure("nonminimal ULEB128")
                return value
            shift += 7

    def natural(self) -> int:
        length = self.uleb()
        magnitude = self.take(length)
        if magnitude[:1] == b"\x00":
            raise DecodeFailure("nonminimal natural")
        return int.from_bytes(magnitude, "big")

    def integer(self) -> int:
        sign = self.byte()
        magnitude = self.natural()
        if sign == 0:
            if magnitude:
                raise DecodeFailure("zero sign with magnitude")
            return 0
        if sign == 1 and magnitude:
            return magnitude
        if sign == 2 and magnitude:
            return -magnitude
        raise DecodeFailure("invalid integer")


def frame(cursor: Cursor, tag: int) -> Cursor:
    if cursor.byte() != tag:
        raise DecodeFailure("wrong frame")
    return Cursor(cursor.take(cursor.uleb()))


def decode_gaussian(cursor: Cursor) -> tuple[Fraction, Fraction]:
    real = cursor.integer()
    imaginary = cursor.integer()
    denominator = cursor.natural()
    if denominator <= 0:
        raise DecodeFailure("invalid denominator")
    return Fraction(real, denominator), Fraction(imaginary, denominator)


def unpack_word(length: int, packed: bytes) -> str:
    codes = {1: "B", 2: "Q", 3: "L"}
    if len(packed) != (length + 3) // 4:
        raise DecodeFailure("word length")
    output = []
    for index in range(length):
        code = (packed[index >> 2] >> (2 * (index & 3))) & 3
        if code not in codes:
            raise DecodeFailure("zero word code")
        output.append(codes[code])
    if length % 4 and packed and packed[-1] >> (2 * (length % 4)):
        raise DecodeFailure("dirty word padding")
    return "".join(output)


def decode_canonical(data: bytes) -> Lifted:
    cursor = Cursor(data)
    if cursor.take(len(CANONICAL_DOMAIN)) != CANONICAL_DOMAIN:
        raise DecodeFailure("canonical magic")
    if cursor.byte() != 1 or cursor.take(32) != RULE_LOCK_SHA256 or cursor.byte() != 6:
        raise DecodeFailure("canonical envelope")

    xi_frame = frame(cursor, 1)
    fields = [xi_frame.natural() for _ in range(6)]
    word_length = xi_frame.uleb()
    word = unpack_word(word_length, xi_frame.take((word_length + 3) // 4))
    xi_frame.finish()
    xi = Xi(*fields, word)

    primary = frame(cursor, 2)
    if primary.byte() != 1:
        raise DecodeFailure("relation constructor")
    completed_count = primary.uleb()
    layers = []
    for _ in range(completed_count + 1):
        point_count = primary.uleb()
        layer = tuple(decode_gaussian(primary) for _ in range(point_count))
        if len(layer) < 2 or layer[0] != (Fraction(0), Fraction(0)):
            raise DecodeFailure("invalid layer")
        if len(set(layer)) != len(layer):
            raise DecodeFailure("duplicate point")
        layers.append(layer)
    primary.finish()

    for tag, payload in (
        (3, b"\x01\x00"),
        (4, b"\x02\x00"),
        (5, b"\x01\x02\x03\x00"),
        (6, b"\x02\x01\x03\x00"),
    ):
        view = frame(cursor, tag)
        if view.take(len(payload)) != payload:
            raise DecodeFailure("view descriptor")
        view.finish()
    cursor.finish()

    state = Lifted(xi, tuple(layers[:-1]), layers[-1])
    if canonical(state) != data:
        raise DecodeFailure("noncanonical state")
    replay = Lifted.initial()
    for retained in word:
        if replay.xi.emit() != retained:
            raise DecodeFailure("word disagrees with recurrence")
        replay = replay.tick()
    if replay != state:
        raise DecodeFailure("state disagrees with recurrence")
    return state


def encode_snapshot(state: Lifted, version: int, binding: Binding) -> bytes:
    logical = canonical(state)
    fingerprint = hashlib.sha256(logical).digest()
    payload = (
        SNAPSHOT_MAGIC
        + bytes([SNAPSHOT_VERSION])
        + RULE_LOCK_SHA256
        + bytes([BINDING_VERSION])
        + binding.encode()
        + natural(version)
        + uleb(len(logical))
        + logical
        + fingerprint
    )
    return payload + hashlib.sha256(payload).digest()


def snapshot_layout(data: bytes) -> tuple[int, int, int]:
    payload = data[:-32]
    cursor = Cursor(payload)
    cursor.take(len(SNAPSHOT_MAGIC) + 1 + 32 + 1 + 32)
    cursor.natural()
    logical_length = cursor.uleb()
    logical_start = cursor.position
    cursor.take(logical_length)
    fingerprint_start = cursor.position
    cursor.take(32)
    cursor.finish()
    return logical_start, logical_length, fingerprint_start


def decode_snapshot(data: bytes, expected: Binding) -> tuple[Lifted, int]:
    if len(data) < 32:
        raise DecodeFailure("truncated snapshot")
    payload, checksum = data[:-32], data[-32:]
    if hashlib.sha256(payload).digest() != checksum:
        raise DecodeFailure("snapshot checksum")
    cursor = Cursor(payload)
    if cursor.take(len(SNAPSHOT_MAGIC)) != SNAPSHOT_MAGIC:
        raise DecodeFailure("snapshot magic")
    if cursor.byte() != SNAPSHOT_VERSION:
        raise DecodeFailure("snapshot version")
    if cursor.take(32) != RULE_LOCK_SHA256:
        raise DecodeFailure("snapshot rule lock")
    if cursor.byte() != BINDING_VERSION:
        raise DecodeFailure("binding version")
    values = [int.from_bytes(cursor.take(8), "big") for _ in range(4)]
    binding = Binding(*values)
    if binding != expected:
        raise DecodeFailure("wrong cell")
    version = cursor.natural()
    logical = cursor.take(cursor.uleb())
    fingerprint = cursor.take(32)
    cursor.finish()
    if hashlib.sha256(logical).digest() != fingerprint:
        raise DecodeFailure("state fingerprint")
    state = decode_canonical(logical)
    if version != len(state.xi.word):
        raise DecodeFailure("version")
    return state, version


def fake_cp12(binding: Binding) -> bytes:
    size = 224
    world_offset = 160
    output = bytearray(size)
    output[:8] = CP12_MAGIC
    output[8:12] = (1).to_bytes(4, "little")
    output[12:16] = (160).to_bytes(4, "little")
    output[16:24] = size.to_bytes(8, "little")
    output[144:152] = world_offset.to_bytes(8, "little")
    output[world_offset:world_offset + 8] = binding.local_commit_id.to_bytes(8, "little")
    output[world_offset + 16:world_offset + 24] = binding.zone_key.to_bytes(8, "little")
    return bytes(output)


def extend_cp12(cp12: bytes, snapshot: bytes) -> bytes:
    return (
        cp12
        + CP12_EXTENSION_MAGIC
        + bytes([CP12_EXTENSION_VERSION])
        + uleb(len(snapshot))
        + snapshot
    )


def expect_failure(action) -> bool:
    try:
        action()
    except DecodeFailure:
        return True
    return False


def main() -> None:
    binding = Binding(0x4000_0300_0000_0000, 103, 0x1122, 0x3344)
    wanted = {0, 15, 45, 103}
    states = {}
    state = Lifted.initial()
    for tick in range(104):
        if tick in wanted:
            states[tick] = state
        state = state.tick()

    snapshots = {tick: encode_snapshot(value, tick, binding) for tick, value in states.items()}
    hashes = {f"tick_{tick}": hashlib.sha256(blob).hexdigest() for tick, blob in snapshots.items()}
    checks = {
        "roundtrip_all_checkpoints": all(
            decode_snapshot(snapshots[tick], binding) == (states[tick], tick)
            for tick in wanted
        ),
        "continuation_after_restore": (
            (lambda restored: _advance(restored, 58))(decode_snapshot(snapshots[45], binding)[0])
            == states[103]
        ),
        "wrong_binding_rejected": expect_failure(
            lambda: decode_snapshot(snapshots[45], Binding(7, 103, 0x1122, 0x3344))
        ),
        "truncation_rejected": expect_failure(lambda: decode_snapshot(snapshots[45][:-1], binding)),
    }

    corrupt_magic = bytearray(snapshots[45])
    corrupt_magic[0] ^= 1
    corrupt_magic[-32:] = hashlib.sha256(corrupt_magic[:-32]).digest()
    checks["magic_rejected_with_valid_checksum"] = expect_failure(
        lambda: decode_snapshot(bytes(corrupt_magic), binding)
    )

    semantic = bytearray(snapshots[1] if 1 in snapshots else encode_snapshot(_advance(Lifted.initial(), 1), 1, binding))
    logical_start, logical_length, fingerprint_start = snapshot_layout(semantic)
    logical = bytearray(semantic[logical_start:logical_start + logical_length])
    outer = Cursor(bytes(logical))
    outer.take(len(CANONICAL_DOMAIN) + 1 + 32 + 1)
    if outer.byte() != 1:
        raise AssertionError("missing Xi frame")
    xi_length = outer.uleb()
    xi_payload_start = outer.position
    xi_payload = Cursor(outer.take(xi_length))
    for _ in range(6):
        xi_payload.natural()
    if xi_payload.uleb() != 1:
        raise AssertionError("expected one primitive")
    packed_absolute = logical_start + xi_payload_start + xi_payload.position
    semantic[packed_absolute] = 2
    changed_logical = bytes(semantic[logical_start:logical_start + logical_length])
    semantic[fingerprint_start:fingerprint_start + 32] = hashlib.sha256(changed_logical).digest()
    semantic[-32:] = hashlib.sha256(semantic[:-32]).digest()
    checks["semantic_word_corruption_rejected_after_rehash"] = expect_failure(
        lambda: decode_snapshot(bytes(semantic), binding)
    )

    cp12 = fake_cp12(binding)
    combined = extend_cp12(cp12, snapshots[45])
    prefix_length = int.from_bytes(combined[16:24], "little")
    checks["cp12_prefix_byte_identical"] = combined[:prefix_length] == cp12
    extension = Cursor(combined[prefix_length:])
    checks["cp12_extension_magic"] = extension.take(len(CP12_EXTENSION_MAGIC)) == CP12_EXTENSION_MAGIC
    checks["cp12_extension_version"] = extension.byte() == 1
    embedded = extension.take(extension.uleb())
    extension.finish()
    checks["cp12_extension_roundtrip"] = decode_snapshot(embedded, binding) == (states[45], 45)

    failed = [name for name, passed in checks.items() if not passed]
    report = {
        "baseline": "ADR-0018 over accepted OI-2",
        "checks_passed": len(checks) - len(failed),
        "checks_total": len(checks),
        "computed_verdict": "PASS" if not failed else "FAIL",
        "failed_checks": failed,
        "snapshot_bytes": {f"tick_{tick}": len(blob) for tick, blob in snapshots.items()},
        "snapshot_sha256": hashes,
    }
    print(json.dumps(report, indent=2, sort_keys=True))
    if failed:
        raise SystemExit(1)


def _advance(state: Lifted, ticks: int) -> Lifted:
    for _ in range(ticks):
        state = state.tick()
    return state


if __name__ == "__main__":
    main()
