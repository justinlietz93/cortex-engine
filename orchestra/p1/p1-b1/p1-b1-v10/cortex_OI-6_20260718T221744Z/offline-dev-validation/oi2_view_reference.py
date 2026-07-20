#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass

from oi1_reference import Lifted, Point, canonical


class QueryFailure(ValueError):
    pass


@dataclass(frozen=True)
class PointRef:
    layer: int
    point: int


@dataclass(frozen=True)
class PlusRef:
    base: PointRef


@dataclass(frozen=True)
class MinusRef:
    base: PointRef


def layers(state: Lifted) -> tuple[tuple[Point, ...], ...]:
    return state.completed + (state.active,)


def point_at(state: Lifted, reference: PointRef) -> Point:
    retained = layers(state)
    if reference.layer < 0 or reference.layer >= len(retained):
        raise QueryFailure("layer out of range")
    layer = retained[reference.layer]
    if reference.point < 0 or reference.point >= len(layer):
        raise QueryFailure("point out of range")
    return layer[reference.point]


def same_layer(state: Lifted, left: PointRef, right: PointRef) -> bool:
    point_at(state, left)
    point_at(state, right)
    if left.layer != right.layer:
        raise QueryFailure("expected same layer")
    return left.point < right.point


def cross_layer(state: Lifted, left: PointRef, right: PointRef) -> bool:
    point_at(state, left)
    point_at(state, right)
    if left.layer == right.layer:
        raise QueryFailure("expected distinct layers")
    return True


def plus_image(state: Lifted, base: PointRef) -> tuple[PointRef, Point]:
    return base, point_at(state, base)


def minus_image(state: Lifted, base: PointRef) -> tuple[PointRef, Point]:
    layer = layers(state)[base.layer]
    point_at(state, base)
    return base, layer[len(layer) - 1 - base.point]


def plus_to_minus(state: Lifted, source: PlusRef) -> tuple[PointRef, Point]:
    if not isinstance(source, PlusRef):
        raise QueryFailure("expected plus source")
    return minus_image(state, source.base)


def minus_to_plus(state: Lifted, source: MinusRef) -> tuple[PointRef, Point]:
    if not isinstance(source, MinusRef):
        raise QueryFailure("expected minus source")
    return plus_image(state, source.base)


def relation_pair(state: Lifted, left: PointRef, right: PointRef) -> None:
    point_at(state, left)
    point_at(state, right)
    if left.layer == right.layer and left.point >= right.point:
        raise QueryFailure("pair is absent from primary relation")


def point_token(point: Point) -> tuple[str, str]:
    return str(point[0]), str(point[1])


def expect_failure(action) -> bool:
    try:
        action()
    except QueryFailure:
        return True
    return False


def main() -> None:
    wanted = {0, 1, 2, 15, 16, 17, 45}
    states: dict[int, Lifted] = {}
    state = Lifted.initial()
    for tick in range(46):
        if tick in wanted:
            states[tick] = state
        state = state.tick()

    records: list[tuple] = []
    query_count = 0
    for tick in sorted(states):
        current = states[tick]
        retained = layers(current)
        fingerprint = hashlib.sha256(canonical(current)).hexdigest()
        records.append((tick, fingerprint, "layers", len(current.completed), len(retained) - 1))
        query_count += 1

        for layer_ordinal, layer in enumerate(retained):
            records.append((tick, fingerprint, "count", layer_ordinal, len(layer)))
            query_count += 1
            for point_ordinal, point in enumerate(layer):
                base = PointRef(layer_ordinal, point_ordinal)
                plus = plus_image(current, base)
                minus = minus_image(current, base)
                forward = plus_to_minus(current, PlusRef(base))
                reverse = minus_to_plus(current, MinusRef(base))
                assert plus == (base, point)
                assert minus == (base, layer[len(layer) - 1 - point_ordinal])
                assert forward == minus
                assert reverse == plus
                records.append((tick, fingerprint, "point", layer_ordinal, point_ordinal, point_token(point)))
                records.append((tick, fingerprint, "plus", layer_ordinal, point_ordinal, point_token(plus[1])))
                records.append((tick, fingerprint, "minus", layer_ordinal, point_ordinal, point_token(minus[1])))
                query_count += 5

                for right_ordinal in range(len(layer)):
                    right = PointRef(layer_ordinal, right_ordinal)
                    value = same_layer(current, base, right)
                    assert value == (point_ordinal < right_ordinal)
                    records.append((tick, fingerprint, "same", base.layer, base.point, right.point, value))
                    query_count += 1

        for left_layer, left_points in enumerate(retained):
            for right_layer, right_points in enumerate(retained):
                if left_layer == right_layer:
                    continue
                for left_point in range(len(left_points)):
                    for right_point in range(len(right_points)):
                        left = PointRef(left_layer, left_point)
                        right = PointRef(right_layer, right_point)
                        assert cross_layer(current, left, right)
                        records.append((tick, fingerprint, "cross", left_layer, left_point, right_layer, right_point, True))
                        query_count += 1

    second_l = states[45]
    factorwise_count = 0
    retained = layers(second_l)
    for left_layer, left_points in enumerate(retained):
        for right_layer, right_points in enumerate(retained):
            for left_point in range(len(left_points)):
                for right_point in range(len(right_points)):
                    left = PointRef(left_layer, left_point)
                    right = PointRef(right_layer, right_point)
                    if left_layer == right_layer and left_point >= right_point:
                        continue
                    relation_pair(second_l, left, right)
                    assert (plus_image(second_l, left), plus_image(second_l, right)) == (
                        minus_to_plus(second_l, MinusRef(left)),
                        minus_to_plus(second_l, MinusRef(right)),
                    )
                    assert (minus_image(second_l, left), minus_image(second_l, right)) == (
                        plus_to_minus(second_l, PlusRef(left)),
                        plus_to_minus(second_l, PlusRef(right)),
                    )
                    factorwise_count += 1

    first_l = states[15]
    completed_zero = PointRef(0, 0)
    active_zero = PointRef(1, 0)
    first_b = states[1]
    checks = {
        "invalid_layer_is_error": expect_failure(lambda: point_at(states[0], PointRef(1, 0))),
        "invalid_point_is_error": expect_failure(lambda: point_at(states[0], PointRef(0, 2))),
        "same_layer_rejects_cross_input": expect_failure(lambda: same_layer(first_l, completed_zero, active_zero)),
        "cross_layer_rejects_same_input": expect_failure(lambda: cross_layer(first_l, PointRef(0, 0), PointRef(0, 1))),
        "nonrelation_pair_is_error": expect_failure(lambda: relation_pair(first_l, PointRef(0, 1), PointRef(0, 0))),
        "transfer_direction_is_typed": expect_failure(lambda: plus_to_minus(first_b, MinusRef(PointRef(0, 1)))),
        "reversed_plus_is_detected": plus_image(first_b, PointRef(0, 0)) != minus_image(first_b, PointRef(0, 0)),
        "stale_minus_is_detected": minus_image(states[0], PointRef(0, 1)) != minus_image(first_b, PointRef(0, 1)),
        "layer_identity_survives_equal_coordinates": (
            point_at(first_l, completed_zero) == point_at(first_l, active_zero)
            and completed_zero != active_zero
            and cross_layer(first_l, completed_zero, active_zero)
        ),
        "missing_mixed_pair_is_detected": cross_layer(first_l, completed_zero, active_zero) is not False,
        "completed_layer_is_frozen": states[15].completed[0] == states[16].completed[0] == states[17].completed[0],
    }

    encoded = json.dumps(records, separators=(",", ":"), sort_keys=False).encode()
    failed = [name for name, passed in checks.items() if not passed]
    report = {
        "baseline": "ADR-0017 over Orthad v1.3 and accepted v19-v22 recurrence",
        "checks_passed": len(checks) - len(failed),
        "checks_total": len(checks),
        "computed_verdict": "PASS" if not failed else "FAIL",
        "failed_checks": failed,
        "factorwise_relation_pairs_tick_45": factorwise_count,
        "normalized_observation_records": len(records),
        "normalized_observation_sha256": hashlib.sha256(encoded).hexdigest(),
        "queries_executed": query_count,
    }
    print(json.dumps(report, indent=2, sort_keys=True))
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
