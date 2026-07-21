#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import json
import math
from dataclasses import dataclass
from fractions import Fraction


RULE_LOCK_SHA256 = bytes.fromhex(
    "23106f22fe176d8d976e37edba209b8f618a0498af5a03e7f4fc5a08d7e86eea"
)
EXPECTED_WORD_SHA256 = "4c2b050028237179f126f2e03504e7a3384daa7d9343bd81a80732a504cd132e"
EXPECTED_U_SHA256 = "692dbeae709515d6a8252c19c4e281109f0377627439488926d672a7c1dde263"
EXPECTED_V_SHA256 = "807e1fe0ef76cf0124b3ffe56dcb55a8706b21ef657f4fb3f0aeaed848ed2157"
EXPECTED_PREFIX_64 = (
    "BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB"
)

Point = tuple[Fraction, Fraction]
ZERO: Point = (Fraction(0), Fraction(0))
ONE: Point = (Fraction(1), Fraction(0))


@dataclass(frozen=True)
class Xi:
    A: int = 0
    u: int = 1
    v: int = 1
    quarter_turns: int = 0
    k: int = 0
    j: int = 1
    word: str = ""

    def phase_positions(self) -> int:
        return 6 * 2**self.A

    def capacity(self) -> int:
        if self.j == 1:
            return 2
        if self.j == 2:
            return 4
        return 2 ** (2 * self.j)

    def emit(self) -> str:
        if self.k < self.phase_positions() - 1:
            next_u, next_v = self.v, self.u + self.v
            can_b = next_u * next_v <= self.capacity()
        else:
            can_b = self.u * self.v < self.capacity()
        if can_b:
            return "B"
        if self.k < self.phase_positions() - 1:
            return "Q"
        return "L"

    def tick(self) -> "Xi":
        primitive = self.emit()
        if primitive == "B":
            return Xi(
                self.A,
                self.v,
                self.u + self.v,
                self.quarter_turns,
                self.k,
                self.j,
                self.word + primitive,
            )
        if primitive == "Q":
            return Xi(
                self.A,
                self.u,
                self.v,
                self.quarter_turns + 1,
                self.k + 1,
                self.j + 1,
                self.word + primitive,
            )
        next_A = self.A + 1
        return Xi(
            next_A,
            self.u,
            self.v,
            self.quarter_turns,
            0,
            1 + 6 * (2**next_A - 1),
            self.word + primitive,
        )


@dataclass(frozen=True)
class Lifted:
    xi: Xi
    completed: tuple[tuple[Point, ...], ...]
    active: tuple[Point, ...]

    @staticmethod
    def initial() -> "Lifted":
        return Lifted(Xi(), (), (ZERO, ONE))

    def tick(self) -> "Lifted":
        before = self.xi
        primitive = before.emit()
        if primitive == "B":
            factor = Fraction(before.u, before.u + before.v)
            determination = multiply_real(self.active[1], factor)
            active = (self.active[0], determination) + self.active[1:]
            completed = self.completed
        elif primitive == "Q":
            active = tuple(multiply_i(point) for point in self.active)
            completed = self.completed
        else:
            completed = self.completed + (self.active,)
            active = (ZERO, ONE)
        return Lifted(before.tick(), completed, active)


def multiply_real(point: Point, value: Fraction) -> Point:
    return point[0] * value, point[1] * value


def multiply_i(point: Point) -> Point:
    return -point[1], point[0]


def uleb(value: int) -> bytes:
    output = bytearray()
    while True:
        byte = value & 0x7F
        value >>= 7
        if value:
            byte |= 0x80
        output.append(byte)
        if not value:
            return bytes(output)


def natural(value: int) -> bytes:
    assert value >= 0
    if value == 0:
        return b"\x00"
    magnitude = value.to_bytes((value.bit_length() + 7) // 8, "big")
    return uleb(len(magnitude)) + magnitude


def integer(value: int) -> bytes:
    sign = 0 if value == 0 else 1 if value > 0 else 2
    return bytes([sign]) + natural(abs(value))


def gaussian(point: Point) -> bytes:
    real, imaginary = point
    denominator = math.lcm(real.denominator, imaginary.denominator)
    real_numerator = real.numerator * (denominator // real.denominator)
    imaginary_numerator = imaginary.numerator * (denominator // imaginary.denominator)
    common = math.gcd(math.gcd(abs(real_numerator), abs(imaginary_numerator)), denominator)
    real_numerator //= common
    imaginary_numerator //= common
    denominator //= common
    return (
        integer(real_numerator)
        + integer(imaginary_numerator)
        + natural(denominator)
    )


def packed_word(word: str) -> bytes:
    codes = {"B": 1, "Q": 2, "L": 3}
    output = bytearray((len(word) + 3) // 4)
    for index, primitive in enumerate(word):
        output[index >> 2] |= codes[primitive] << (2 * (index & 3))
    return bytes(output)


def frame(tag: int, payload: bytes) -> bytes:
    return bytes([tag]) + uleb(len(payload)) + payload


def canonical(state: Lifted) -> bytes:
    xi = b"".join(
        natural(value)
        for value in (
            state.xi.A,
            state.xi.u,
            state.xi.v,
            state.xi.quarter_turns,
            state.xi.k,
            state.xi.j,
        )
    )
    xi += uleb(len(state.xi.word)) + packed_word(state.xi.word)

    primary = b"\x01" + uleb(len(state.completed))
    for layer in state.completed + (state.active,):
        primary += uleb(len(layer))
        primary += b"".join(gaussian(point) for point in layer)

    return (
        b"CORTEX-ORTHAD-LIFTED-STATE\x00"
        + b"\x01"
        + RULE_LOCK_SHA256
        + b"\x06"
        + frame(1, xi)
        + frame(2, primary)
        + frame(3, b"\x01\x00")
        + frame(4, b"\x02\x00")
        + frame(5, b"\x01\x02\x03\x00")
        + frame(6, b"\x02\x01\x03\x00")
    )


def magnitude_sha256(value: int) -> str:
    magnitude = value.to_bytes((value.bit_length() + 7) // 8, "big")
    return hashlib.sha256(magnitude).hexdigest()


def main() -> None:
    checks: dict[str, bool] = {}
    fingerprints: dict[str, str] = {}
    lifted = Lifted.initial()
    fingerprints["tick_0"] = hashlib.sha256(canonical(lifted)).hexdigest()
    checks["initial_fingerprint"] = (
        fingerprints["tick_0"]
        == "24bbcb36a4eda650ff6473ea76a9bff846ea7cfa7964e41e09c9f407a54124c0"
    )

    l_ticks: list[int] = []
    states: dict[int, Lifted] = {0: lifted}
    for tick in range(1, 104):
        primitive = lifted.xi.emit()
        lifted = lifted.tick()
        if primitive == "L":
            l_ticks.append(tick)
        if tick in {1, 2, 15, 16, 17, 45, 103}:
            states[tick] = lifted
            fingerprints[f"tick_{tick}"] = hashlib.sha256(canonical(lifted)).hexdigest()

    checks["pre_tick_B_factor"] = states[1].active[1] == (Fraction(1, 2), Fraction(0))
    checks["first_Q"] = states[2].active[1] == (Fraction(0), Fraction(1, 2))
    checks["first_L"] = (
        states[15].xi.word == "BQQBBBQBQBBQBBL"
        and tuple(map(len, states[15].completed + (states[15].active,))) == (11, 2)
    )
    checks["post_L_B"] = states[16].active[1] == (Fraction(55, 144), Fraction(0))
    checks["post_L_Q"] = states[17].active[1] == (Fraction(0), Fraction(55, 144))
    checks["first_three_L_ticks"] = l_ticks == [15, 45, 103]
    checks["second_L_layers"] = tuple(
        map(len, states[45].completed + (states[45].active,))
    ) == (11, 20, 2)
    checks["third_L_layers"] = tuple(
        map(len, states[103].completed + (states[103].active,))
    ) == (11, 20, 36, 2)

    xi = Xi()
    counts = {"B": 0, "Q": 0, "L": 0}
    for _ in range(10_000):
        primitive = xi.emit()
        counts[primitive] += 1
        xi = xi.tick()
    checks["word_10000"] = hashlib.sha256(xi.word.encode()).hexdigest() == EXPECTED_WORD_SHA256
    checks["pair_10000"] = (
        magnitude_sha256(xi.u) == EXPECTED_U_SHA256
        and magnitude_sha256(xi.v) == EXPECTED_V_SHA256
    )
    checks["state_10000"] = (
        counts == {"B": 5903, "Q": 4088, "L": 9}
        and (xi.A, xi.k, xi.j, xi.quarter_turns) == (9, 1031, 4098, 4088)
        and xi.word[:64] == EXPECTED_PREFIX_64
    )

    failed = [name for name, passed in checks.items() if not passed]
    report = {
        "baseline": "Orthad v1.3 and accepted v19-v22 recurrence",
        "checks_passed": len(checks) - len(failed),
        "checks_total": len(checks),
        "computed_verdict": "PASS" if not failed else "FAIL",
        "failed_checks": failed,
        "canonical_fingerprints": fingerprints,
        "ticks_10000": {
            "counts": counts,
            "A": xi.A,
            "k": xi.k,
            "j": xi.j,
            "quarter_turns": xi.quarter_turns,
            "word_sha256": hashlib.sha256(xi.word.encode()).hexdigest(),
            "u_magnitude_sha256": magnitude_sha256(xi.u),
            "v_magnitude_sha256": magnitude_sha256(xi.v),
        },
    }
    print(json.dumps(report, indent=2, sort_keys=True))
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
