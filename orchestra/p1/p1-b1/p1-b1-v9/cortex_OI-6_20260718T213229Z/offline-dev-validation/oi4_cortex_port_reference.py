#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import json
from dataclasses import FrozenInstanceError, dataclass
from fractions import Fraction

from oi1_reference import Lifted, canonical
from oi2_view_reference import (
    MinusRef,
    PlusRef,
    PointRef,
    cross_layer,
    layers,
    minus_image,
    minus_to_plus,
    plus_image,
    plus_to_minus,
    point_at,
    relation_pair,
    same_layer,
)


class ReadFailure(ValueError):
    pass


@dataclass(frozen=True)
class Binding:
    state_version: int
    state_fingerprint: str


@dataclass(frozen=True)
class Observation:
    contract_version: int
    binding: Binding
    query: tuple
    value: object


class ReadPort:
    def __init__(self, state: Lifted, state_version: int, expected: Binding | None = None):
        fingerprint = hashlib.sha256(canonical(state)).hexdigest()
        current = Binding(state_version, fingerprint)
        if expected is not None and current.state_version != expected.state_version:
            raise ReadFailure("stale version")
        if expected is not None and current.state_fingerprint != expected.state_fingerprint:
            raise ReadFailure("stale fingerprint")
        self._state = state
        self._binding = current

    @property
    def binding(self) -> Binding:
        return self._binding

    def observe(self, query: tuple) -> Observation:
        name = query[0]
        args = query[1:]
        retained = layers(self._state)
        if name == "layer_summary" and not args:
            value = (len(self._state.completed), len(retained) - 1)
        elif name == "point_count" and len(args) == 1:
            layer = args[0]
            if layer < 0 or layer >= len(retained):
                raise ReadFailure("layer out of range")
            value = len(retained[layer])
        elif name == "primary_point" and len(args) == 1:
            value = point_at(self._state, args[0])
        elif name == "same_layer_membership" and len(args) == 2:
            value = same_layer(self._state, args[0], args[1])
        elif name == "cross_layer_membership" and len(args) == 2:
            value = cross_layer(self._state, args[0], args[1])
        elif name == "plus_chart_image" and len(args) == 1:
            value = plus_image(self._state, args[0])
        elif name == "minus_chart_image" and len(args) == 1:
            value = minus_image(self._state, args[0])
        elif name == "plus_to_minus_image" and len(args) == 1:
            if not isinstance(args[0], PlusRef):
                raise ReadFailure("wrong transfer source")
            value = plus_to_minus(self._state, args[0])
        elif name == "minus_to_plus_image" and len(args) == 1:
            if not isinstance(args[0], MinusRef):
                raise ReadFailure("wrong transfer source")
            value = minus_to_plus(self._state, args[0])
        elif name in {
            "plus_chart_relation_image",
            "minus_chart_relation_image",
            "plus_to_minus_relation_image",
            "minus_to_plus_relation_image",
        } and len(args) == 2:
            left, right = args
            if name == "plus_to_minus_relation_image":
                if not isinstance(left, PlusRef) or not isinstance(right, PlusRef):
                    raise ReadFailure("wrong transfer source")
                left, right = left.base, right.base
            elif name == "minus_to_plus_relation_image":
                if not isinstance(left, MinusRef) or not isinstance(right, MinusRef):
                    raise ReadFailure("wrong transfer source")
                left, right = left.base, right.base
            relation_pair(self._state, left, right)
            if name in {"plus_chart_relation_image", "minus_to_plus_relation_image"}:
                value = (plus_image(self._state, left), plus_image(self._state, right))
            else:
                value = (minus_image(self._state, left), minus_image(self._state, right))
        else:
            raise ReadFailure("query is outside the exact read contract")
        return Observation(1, self._binding, query, value)


def ref_token(reference: PointRef | PlusRef | MinusRef) -> list:
    kind = "point"
    if isinstance(reference, PlusRef):
        kind = "plus"
        reference = reference.base
    elif isinstance(reference, MinusRef):
        kind = "minus"
        reference = reference.base
    return [kind, reference.layer, reference.point]


def point_token(point) -> list[str]:
    return [str(point[0]), str(point[1])]


def query_token(query: tuple) -> list:
    return [
        query[0],
        *[
            ref_token(value) if isinstance(value, (PointRef, PlusRef, MinusRef)) else value
            for value in query[1:]
        ],
    ]


def value_token(value):
    if isinstance(value, bool) or isinstance(value, int):
        return value
    if isinstance(value, PointRef):
        return ref_token(value)
    if isinstance(value, tuple):
        if len(value) == 2 and isinstance(value[0], PointRef):
            return [ref_token(value[0]), point_token(value[1])]
        if len(value) == 2 and all(isinstance(part, Fraction) for part in value):
            return point_token(value)
        if len(value) == 2 and all(isinstance(part, int) for part in value):
            return list(value)
        return [value_token(part) for part in value]
    return point_token(value)


def expect_failure(action) -> bool:
    try:
        action()
    except (ReadFailure, FrozenInstanceError, AttributeError, TypeError):
        return True
    return False


def main() -> None:
    wanted = {0, 15, 45, 103}
    states: dict[int, Lifted] = {}
    state = Lifted.initial()
    for tick in range(104):
        if tick in wanted:
            states[tick] = state
        state = state.tick()

    records: list[list] = []
    query_count = 0
    for tick in sorted(states):
        port = ReadPort(states[tick], tick)
        retained = layers(states[tick])
        queries: list[tuple] = [("layer_summary",)]
        for layer_ordinal, layer in enumerate(retained):
            queries.append(("point_count", layer_ordinal))
            for point_ordinal in range(len(layer)):
                point = PointRef(layer_ordinal, point_ordinal)
                queries.extend(
                    [
                        ("primary_point", point),
                        ("plus_chart_image", point),
                        ("minus_chart_image", point),
                        ("plus_to_minus_image", PlusRef(point)),
                        ("minus_to_plus_image", MinusRef(point)),
                    ]
                )
                for right_ordinal in range(len(layer)):
                    queries.append(
                        (
                            "same_layer_membership",
                            point,
                            PointRef(layer_ordinal, right_ordinal),
                        )
                    )

        for left_layer, left_points in enumerate(retained):
            for right_layer, right_points in enumerate(retained):
                for left_ordinal in range(len(left_points)):
                    for right_ordinal in range(len(right_points)):
                        left = PointRef(left_layer, left_ordinal)
                        right = PointRef(right_layer, right_ordinal)
                        if left_layer != right_layer:
                            queries.append(("cross_layer_membership", left, right))
                        if left_layer == right_layer and left_ordinal >= right_ordinal:
                            continue
                        queries.extend(
                            [
                                ("plus_chart_relation_image", left, right),
                                ("minus_chart_relation_image", left, right),
                                (
                                    "plus_to_minus_relation_image",
                                    PlusRef(left),
                                    PlusRef(right),
                                ),
                                (
                                    "minus_to_plus_relation_image",
                                    MinusRef(left),
                                    MinusRef(right),
                                ),
                            ]
                        )

        for query in queries:
            observation = port.observe(query)
            records.append(
                [
                    observation.contract_version,
                    observation.binding.state_version,
                    observation.binding.state_fingerprint,
                    query_token(observation.query),
                    value_token(observation.value),
                ]
            )
            query_count += 1

    old_port = ReadPort(states[45], 45)
    tick_45_bytes = canonical(states[45])
    sample = old_port.observe(("layer_summary",))
    queried = Lifted.initial()
    for tick in range(103):
        ReadPort(queried, tick).observe(("layer_summary",))
        queried = queried.tick()

    checks = {
        "observation_is_exactly_bound": (
            sample.binding == old_port.binding
            and sample.binding.state_fingerprint
            == hashlib.sha256(tick_45_bytes).hexdigest()
        ),
        "observation_is_immutable": expect_failure(
            lambda: setattr(sample, "value", None)
        ),
        "stale_version_is_rejected": expect_failure(
            lambda: ReadPort(states[45], 45, Binding(44, old_port.binding.state_fingerprint))
        ),
        "stale_fingerprint_is_rejected": expect_failure(
            lambda: ReadPort(states[45], 45, Binding(45, "00" * 32))
        ),
        "unknown_query_is_rejected": expect_failure(
            lambda: old_port.observe(("unknown",))
        ),
        "primitive_input_is_rejected": expect_failure(
            lambda: old_port.observe(("primitive", "B"))
        ),
        "host_cadence_input_is_rejected": expect_failure(
            lambda: old_port.observe(("frame", 60))
        ),
        "port_has_no_tick_method": not hasattr(old_port, "tick"),
        "port_has_no_component_setter": not hasattr(old_port, "set_component"),
        "reordered_reads_publish_no_state": (
            old_port.observe(("primary_point", PointRef(0, 0))).binding
            == old_port.observe(("layer_summary",)).binding
            and canonical(states[45]) == tick_45_bytes
        ),
        "query_cadence_changes_no_prefix": queried == states[103],
        "transfer_sources_are_typed": expect_failure(
            lambda: old_port.observe(
                ("plus_to_minus_image", MinusRef(PointRef(0, 0)))
            )
        ),
    }

    encoded = json.dumps(records, separators=(",", ":"), sort_keys=False).encode()
    failed = [name for name, passed in checks.items() if not passed]
    report = {
        "baseline": "ADR-0019 over accepted OI-3",
        "checks_passed": len(checks) - len(failed),
        "checks_total": len(checks),
        "computed_verdict": "PASS" if not failed else "FAIL",
        "failed_checks": failed,
        "normalized_port_observations": len(records),
        "normalized_port_sha256": hashlib.sha256(encoded).hexdigest(),
        "queries_executed": query_count,
        "read_contract_version": 1,
    }
    print(json.dumps(report, indent=2, sort_keys=True))
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
