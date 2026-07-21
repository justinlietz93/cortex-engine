#!/usr/bin/env python3
from __future__ import annotations

import argparse
import csv
import json
import math
from dataclasses import dataclass
from fractions import Fraction
from pathlib import Path
from typing import Iterable, Sequence


@dataclass(frozen=True)
class GaussianFraction:
    real: Fraction
    imag: Fraction

    @staticmethod
    def zero() -> "GaussianFraction":
        return GaussianFraction(Fraction(0), Fraction(0))

    @staticmethod
    def one() -> "GaussianFraction":
        return GaussianFraction(Fraction(1), Fraction(0))

    def __add__(self, other: "GaussianFraction") -> "GaussianFraction":
        return GaussianFraction(self.real + other.real, self.imag + other.imag)

    def __sub__(self, other: "GaussianFraction") -> "GaussianFraction":
        return GaussianFraction(self.real - other.real, self.imag - other.imag)

    def mul_i(self) -> "GaussianFraction":
        return GaussianFraction(-self.imag, self.real)

    def scale(self, value: Fraction) -> "GaussianFraction":
        return GaussianFraction(self.real * value, self.imag * value)

    def conjugate(self) -> "GaussianFraction":
        return GaussianFraction(self.real, -self.imag)

    def multiply(self, other: "GaussianFraction") -> "GaussianFraction":
        return GaussianFraction(
            self.real * other.real - self.imag * other.imag,
            self.real * other.imag + self.imag * other.real,
        )

    def norm_sq(self) -> Fraction:
        return self.real * self.real + self.imag * self.imag

    def to_complex(self) -> complex:
        return complex(float(self.real), float(self.imag))

    def exact_text(self) -> str:
        def q(value: Fraction) -> str:
            if value.denominator == 1:
                return str(value.numerator)
            return f"{value.numerator}/{value.denominator}"

        if self.imag == 0:
            return q(self.real)
        if self.real == 0:
            return f"{q(self.imag)}i"
        sign = "+" if self.imag > 0 else "-"
        return f"{q(self.real)}{sign}{q(abs(self.imag))}i"


@dataclass(frozen=True)
class RelationSample:
    label: str
    kind: str
    source_layer: int
    target_layer: int
    source_point: int
    target_point: int
    value: GaussianFraction


@dataclass
class ExactOrthadState:
    domain: int
    u: int
    v: int
    quarter_turns: int
    k: int
    j: int
    word: str
    completed: list[list[GaussianFraction]]
    active: list[GaussianFraction]

    @staticmethod
    def initial() -> "ExactOrthadState":
        return ExactOrthadState(
            domain=0,
            u=1,
            v=1,
            quarter_turns=0,
            k=0,
            j=1,
            word="",
            completed=[],
            active=[GaussianFraction.zero(), GaussianFraction.one()],
        )

    def clone(self) -> "ExactOrthadState":
        return ExactOrthadState(
            domain=self.domain,
            u=self.u,
            v=self.v,
            quarter_turns=self.quarter_turns,
            k=self.k,
            j=self.j,
            word=self.word,
            completed=[list(layer) for layer in self.completed],
            active=list(self.active),
        )

    @property
    def layers(self) -> list[list[GaussianFraction]]:
        return [*self.completed, self.active]

    def phase_positions(self) -> int:
        return 6 * (2**self.domain)

    def capacity(self) -> int:
        if self.j == 1:
            return 2
        if self.j == 2:
            return 4
        return 2 ** (2 * self.j)

    def emit(self) -> str:
        terminal = self.k == self.phase_positions() - 1
        current_product = self.u * self.v
        current_capacity = self.capacity()
        if terminal:
            return "B" if current_product < current_capacity else "L"
        if current_product >= current_capacity:
            return "Q"
        next_u = self.v
        next_v = self.u + self.v
        return "B" if next_u * next_v <= current_capacity else "Q"

    def tick(self) -> str:
        primitive = self.emit()
        if primitive == "B":
            old_u = self.u
            old_v = self.v
            factor = Fraction(old_u, old_u + old_v)
            new_point = self.active[1].scale(factor)
            if new_point in self.active:
                raise RuntimeError("B failed to create a new exact determination")
            self.active = [self.active[0], new_point, *self.active[1:]]
            self.u = old_v
            self.v = old_u + old_v
        elif primitive == "Q":
            self.active = [point.mul_i() for point in self.active]
            self.quarter_turns += 1
            self.k += 1
            self.j += 1
        elif primitive == "L":
            self.completed.append(list(self.active))
            self.active = [GaussianFraction.zero(), GaussianFraction.one()]
            self.domain += 1
            self.k = 0
            self.j = self.phase_positions() - 5
        else:
            raise RuntimeError(f"unknown primitive {primitive}")
        self.word += primitive
        self.validate()
        return primitive

    def validate(self) -> None:
        if self.u < 1 or self.u > self.v:
            raise RuntimeError("pair invariant failed")
        if self.k >= self.phase_positions():
            raise RuntimeError("domain position invariant failed")
        if self.j != self.phase_positions() - 5 + self.k:
            raise RuntimeError("j invariant failed")
        for layer in self.layers:
            if len(layer) < 2 or layer[0] != GaussianFraction.zero():
                raise RuntimeError("axis origin invariant failed")
            if len(set(layer)) != len(layer):
                raise RuntimeError("axis uniqueness invariant failed")


def primary_relation_field(state: ExactOrthadState) -> list[RelationSample]:
    samples: list[RelationSample] = []
    layers = state.layers
    active_layer = len(layers) - 1
    for layer_ordinal, layer in enumerate(layers):
        kind = "within_active" if layer_ordinal == active_layer else "within_completed"
        for left in range(len(layer)):
            for right in range(left + 1, len(layer)):
                samples.append(
                    RelationSample(
                        label=f"W:{layer_ordinal}:{left}:{right}",
                        kind=kind,
                        source_layer=layer_ordinal,
                        target_layer=layer_ordinal,
                        source_point=left,
                        target_point=right,
                        value=layer[right] - layer[left],
                    )
                )
    for source_layer, source in enumerate(layers):
        for target_layer, target in enumerate(layers):
            if source_layer == target_layer:
                continue
            for source_point, left in enumerate(source):
                for target_point, right in enumerate(target):
                    samples.append(
                        RelationSample(
                            label=(
                                f"C:{source_layer}:{target_layer}:"
                                f"{source_point}:{target_point}"
                            ),
                            kind="cross",
                            source_layer=source_layer,
                            target_layer=target_layer,
                            source_point=source_point,
                            target_point=target_point,
                            value=right - left,
                        )
                    )
    return samples


def covariance_eigenvalues(values: Sequence[complex]) -> tuple[float, float]:
    if not values:
        return 0.0, 0.0
    mean_real = sum(value.real for value in values) / len(values)
    mean_imag = sum(value.imag for value in values) / len(values)
    cxx = sum((value.real - mean_real) ** 2 for value in values) / len(values)
    cyy = sum((value.imag - mean_imag) ** 2 for value in values) / len(values)
    cxy = sum(
        (value.real - mean_real) * (value.imag - mean_imag) for value in values
    ) / len(values)
    trace = cxx + cyy
    discriminant = max(0.0, (cxx - cyy) ** 2 + 4.0 * cxy * cxy)
    root = math.sqrt(discriminant)
    return (trace + root) / 2.0, (trace - root) / 2.0


def exact_doubled_area(
    left: GaussianFraction,
    center: GaussianFraction,
    right: GaussianFraction,
) -> Fraction:
    first = center - left
    second = right - left
    return first.real * second.imag - first.imag * second.real


def geometry_metrics(state: ExactOrthadState) -> dict[str, int | float | str]:
    points = [point for layer in state.layers for point in layer]
    relations = primary_relation_field(state)
    relation_values = [sample.value.to_complex() for sample in relations]
    lambda_max, lambda_min = covariance_eigenvalues(relation_values)
    nonzero_triangles = 0
    max_abs_area = Fraction(0)
    triangle_witness = ""
    for left in range(len(points)):
        for center in range(left + 1, len(points)):
            for right in range(center + 1, len(points)):
                area = exact_doubled_area(points[left], points[center], points[right])
                if area != 0:
                    nonzero_triangles += 1
                    if abs(area) > max_abs_area:
                        max_abs_area = abs(area)
                        triangle_witness = (
                            f"({points[left].exact_text()},"
                            f"{points[center].exact_text()},"
                            f"{points[right].exact_text()})"
                        )
    rank = 0
    if lambda_max > 1e-28:
        rank = 1
    if lambda_min > max(1e-28, lambda_max * 1e-12):
        rank = 2
    return {
        "domain": state.domain,
        "completed_layers": len(state.completed),
        "active_layer": len(state.completed),
        "point_count": len(points),
        "relation_count": len(relations),
        "relation_lambda_max": lambda_max,
        "relation_lambda_min": lambda_min,
        "relation_rank": rank,
        "nonzero_triangle_count": nonzero_triangles,
        "max_abs_doubled_area": float(max_abs_area),
        "max_abs_doubled_area_exact": str(max_abs_area),
        "triangle_witness": triangle_witness,
    }


def inner_product(left: Sequence[complex], right: Sequence[complex]) -> complex:
    return sum(a.conjugate() * b for a, b in zip(left, right, strict=True))


def compare_relation_fields(
    before: Sequence[RelationSample], after: Sequence[RelationSample]
) -> dict[str, float | int | bool]:
    before_map = {sample.label: sample for sample in before}
    after_map = {sample.label: sample for sample in after}
    if before_map.keys() != after_map.keys():
        return {
            "comparable": False,
            "fidelity": math.nan,
            "chordal_distance": math.nan,
            "aligned_residual_ratio": math.nan,
            "alignment_phase": math.nan,
            "residual_ipr": math.nan,
            "effective_residual_support": math.nan,
            "within_completed_fraction": math.nan,
            "within_active_fraction": math.nan,
            "cross_fraction": math.nan,
        }
    labels = sorted(before_map)
    left = [before_map[label].value.to_complex() for label in labels]
    right = [after_map[label].value.to_complex() for label in labels]
    norm_left = sum(abs(value) ** 2 for value in left)
    norm_right = sum(abs(value) ** 2 for value in right)
    overlap = inner_product(left, right)
    if norm_left == 0.0 or norm_right == 0.0:
        raise RuntimeError("zero relation field norm")
    fidelity = abs(overlap) ** 2 / (norm_left * norm_right)
    alignment = overlap / abs(overlap) if overlap != 0 else 1.0 + 0.0j
    residuals = [b - alignment * a for a, b in zip(left, right, strict=True)]
    residual_energy = [abs(value) ** 2 for value in residuals]
    total_residual = sum(residual_energy)
    total_scale = norm_left + norm_right
    aligned_ratio = total_residual / total_scale if total_scale else 0.0
    ipr = (
        sum(value * value for value in residual_energy) / (total_residual**2)
        if total_residual > 1e-30
        else 0.0
    )
    class_energy = {"within_completed": 0.0, "within_active": 0.0, "cross": 0.0}
    for label, energy in zip(labels, residual_energy, strict=True):
        class_energy[before_map[label].kind] += energy
    if total_residual > 0.0:
        fractions = {key: value / total_residual for key, value in class_energy.items()}
    else:
        fractions = {key: 0.0 for key in class_energy}
    return {
        "comparable": True,
        "fidelity": fidelity,
        "chordal_distance": max(0.0, 1.0 - fidelity),
        "aligned_residual_ratio": aligned_ratio,
        "alignment_phase": math.atan2(alignment.imag, alignment.real),
        "residual_ipr": ipr,
        "effective_residual_support": 1.0 / ipr if ipr > 0.0 else 0.0,
        "within_completed_fraction": fractions["within_completed"],
        "within_active_fraction": fractions["within_active"],
        "cross_fraction": fractions["cross"],
    }


def qgt_candidate(first_l: ExactOrthadState, post_l_b: ExactOrthadState) -> dict[str, float | str]:
    old_layer = first_l.completed[0]
    active = post_l_b.active
    if len(active) != 3:
        raise RuntimeError("first post-L B active layer is not three-point")
    c = active[1].real
    old_norm_sq = sum(point.norm_sq() for point in old_layer)
    active_norm_sq = Fraction(1) + c * c
    total_norm_sq = old_norm_sq + active_norm_sq
    g_cc = (old_norm_sq + 1) / (total_norm_sq * total_norm_sq)
    g_phiphi = active_norm_sq * old_norm_sq / (total_norm_sq * total_norm_sq)
    imag_q_cphi = c * old_norm_sq / (total_norm_sq * total_norm_sq)
    omega_cphi = -2 * imag_q_cphi
    det_g = g_cc * g_phiphi
    det_omega = omega_cphi * omega_cphi
    return {
        "old_norm_sq_exact": str(old_norm_sq),
        "old_norm_sq": float(old_norm_sq),
        "c_exact": str(c),
        "c": float(c),
        "active_norm_sq_exact": str(active_norm_sq),
        "active_norm_sq": float(active_norm_sq),
        "total_norm_sq_exact": str(total_norm_sq),
        "total_norm_sq": float(total_norm_sq),
        "g_cc_exact": str(g_cc),
        "g_cc": float(g_cc),
        "g_phiphi_exact": str(g_phiphi),
        "g_phiphi": float(g_phiphi),
        "imag_q_cphi_exact": str(imag_q_cphi),
        "imag_q_cphi": float(imag_q_cphi),
        "omega_cphi_exact": str(omega_cphi),
        "omega_cphi": float(omega_cphi),
        "det_g_exact": str(det_g),
        "det_g": float(det_g),
        "det_omega_exact": str(det_omega),
        "det_omega": float(det_omega),
    }


def causal_bargmann_phase(
    first: Sequence[RelationSample],
    second: Sequence[RelationSample],
    third: Sequence[RelationSample],
) -> float | None:
    maps = [{sample.label: sample.value.to_complex() for sample in field} for field in (first, second, third)]
    if not (maps[0].keys() == maps[1].keys() == maps[2].keys()):
        return None
    labels = sorted(maps[0])
    vectors = [[mapping[label] for label in labels] for mapping in maps]
    product = (
        inner_product(vectors[0], vectors[1])
        * inner_product(vectors[1], vectors[2])
        * inner_product(vectors[2], vectors[0])
    )
    return math.atan2(product.imag, product.real)


def write_csv(path: Path, rows: Sequence[dict[str, object]]) -> None:
    if not rows:
        raise RuntimeError(f"no rows for {path}")
    fieldnames: list[str] = []
    seen: set[str] = set()
    for row in rows:
        for key in row:
            if key not in seen:
                seen.add(key)
                fieldnames.append(key)
    with path.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def run_probe(ticks: int, output: Path) -> dict[str, object]:
    output.mkdir(parents=True, exist_ok=True)
    state = ExactOrthadState.initial()
    states = [state.clone()]
    primitives = ["INITIAL"]
    state_rows: list[dict[str, object]] = []
    transition_rows: list[dict[str, object]] = []
    relation_rows: list[dict[str, object]] = []
    triplet_rows: list[dict[str, object]] = []

    initial_geometry = geometry_metrics(state)
    state_rows.append(
        {
            "causal_index": 0,
            "primitive": "INITIAL",
            "word": "",
            "u": state.u,
            "v": state.v,
            "quarter_turns": state.quarter_turns,
            "k": state.k,
            "j": state.j,
            **initial_geometry,
        }
    )
    previous_field = primary_relation_field(state)
    field_history = [previous_field]
    first_l_index: int | None = None

    for causal_index in range(1, ticks + 1):
        primitive = state.tick()
        if primitive == "L" and first_l_index is None:
            first_l_index = causal_index
        current = state.clone()
        states.append(current)
        primitives.append(primitive)
        current_field = primary_relation_field(current)
        current_geometry = geometry_metrics(current)
        state_rows.append(
            {
                "causal_index": causal_index,
                "primitive": primitive,
                "word": current.word,
                "u": current.u,
                "v": current.v,
                "quarter_turns": current.quarter_turns,
                "k": current.k,
                "j": current.j,
                **current_geometry,
            }
        )
        transition = compare_relation_fields(previous_field, current_field)
        transition_rows.append(
            {
                "from_causal_index": causal_index - 1,
                "to_causal_index": causal_index,
                "primitive": primitive,
                "domain_before": states[-2].domain,
                "domain_after": current.domain,
                **transition,
            }
        )
        if transition["comparable"]:
            before_map = {sample.label: sample for sample in previous_field}
            after_map = {sample.label: sample for sample in current_field}
            labels = sorted(before_map)
            left = [before_map[label].value.to_complex() for label in labels]
            right = [after_map[label].value.to_complex() for label in labels]
            overlap = inner_product(left, right)
            alignment = overlap / abs(overlap) if overlap != 0 else 1.0 + 0.0j
            for label in labels:
                before_value = before_map[label].value.to_complex()
                after_value = after_map[label].value.to_complex()
                residual = after_value - alignment * before_value
                relation_rows.append(
                    {
                        "from_causal_index": causal_index - 1,
                        "to_causal_index": causal_index,
                        "primitive": primitive,
                        "label": label,
                        "kind": before_map[label].kind,
                        "source_layer": before_map[label].source_layer,
                        "target_layer": before_map[label].target_layer,
                        "source_point": before_map[label].source_point,
                        "target_point": before_map[label].target_point,
                        "before_real": before_value.real,
                        "before_imag": before_value.imag,
                        "after_real": after_value.real,
                        "after_imag": after_value.imag,
                        "residual_real": residual.real,
                        "residual_imag": residual.imag,
                        "residual_energy": abs(residual) ** 2,
                    }
                )
        field_history.append(current_field)
        if len(field_history) >= 3:
            phase = causal_bargmann_phase(
                field_history[-3], field_history[-2], field_history[-1]
            )
            if phase is not None:
                triplet_rows.append(
                    {
                        "start_causal_index": causal_index - 2,
                        "middle_causal_index": causal_index - 1,
                        "end_causal_index": causal_index,
                        "first_primitive": primitives[-2],
                        "second_primitive": primitives[-1],
                        "bargmann_phase": phase,
                    }
                )
        previous_field = current_field

    if first_l_index is None or first_l_index + 2 > len(states) - 1:
        raise RuntimeError("probe did not reach first L and the first post-L B/Q pair")

    first_l_state = states[first_l_index]
    post_l_b_state = states[first_l_index + 1]
    post_l_q_state = states[first_l_index + 2]
    if primitives[first_l_index + 1] != "B" or primitives[first_l_index + 2] != "Q":
        raise RuntimeError("first post-L continuation is not B then Q")

    qgt = qgt_candidate(first_l_state, post_l_b_state)
    pre_l_q = [
        row
        for row in transition_rows
        if row["primitive"] == "Q"
        and row["domain_before"] == 0
        and row["comparable"]
    ]
    post_l_q = [
        row
        for row in transition_rows
        if row["primitive"] == "Q"
        and row["domain_before"] >= 1
        and row["comparable"]
    ]
    first_l_geometry = state_rows[first_l_index]
    first_post_l_q = transition_rows[first_l_index + 1]

    gates = {
        "accepted_prefix_match_64": state.word[:64]
        == "BQQBBBQBQBBQBBLBQBQBBQBQBBQBQBQBBQBQBBQBQBBBLQBQBBQBQBBQBQBBQBQB",
        "first_l_at_15": first_l_index == 15,
        "pre_l_relation_rank_one": state_rows[first_l_index - 1]["relation_rank"] == 1,
        "first_l_relation_rank_two": first_l_geometry["relation_rank"] == 2,
        "first_l_nonzero_triangle": first_l_geometry["nonzero_triangle_count"] > 0,
        "pre_l_q_projectively_vertical": max(
            float(row["chordal_distance"]) for row in pre_l_q
        )
        < 1e-12,
        "first_post_l_q_projectively_nontrivial": float(
            first_post_l_q["chordal_distance"]
        )
        > 1e-6,
        "first_post_l_q_cross_interface_loaded": float(
            first_post_l_q["cross_fraction"]
        )
        > 0.5,
        "qgt_metric_positive": float(qgt["g_cc"]) > 0.0
        and float(qgt["g_phiphi"]) > 0.0
        and float(qgt["det_g"]) > 0.0,
        "qgt_curvature_nonzero": abs(float(qgt["omega_cphi"])) > 1e-12,
    }

    q_candidates = sorted(
        [row for row in transition_rows if row["primitive"] == "Q" and row["comparable"]],
        key=lambda row: float(row["chordal_distance"]),
        reverse=True,
    )
    particle_candidates = sorted(
        [
            row
            for row in transition_rows
            if row["comparable"] and float(row["aligned_residual_ratio"]) > 1e-20
        ],
        key=lambda row: (
            float(row["residual_ipr"]),
            float(row["cross_fraction"]),
            float(row["aligned_residual_ratio"]),
        ),
        reverse=True,
    )

    summary = {
        "probe": "first-L geometry/QGT relation-field search",
        "causal_index_is_not_physical_time": True,
        "ticks_executed": ticks,
        "final_word_prefix_64": state.word[:64],
        "first_l_causal_index": first_l_index,
        "first_l_geometry": {
            key: first_l_geometry[key]
            for key in (
                "point_count",
                "relation_count",
                "relation_lambda_max",
                "relation_lambda_min",
                "relation_rank",
                "nonzero_triangle_count",
                "max_abs_doubled_area",
                "max_abs_doubled_area_exact",
                "triangle_witness",
            )
        },
        "first_post_l_q": first_post_l_q,
        "qgt_candidate": qgt,
        "gates": gates,
        "all_gates_pass": all(gates.values()),
        "strongest_q_transition_candidates": q_candidates[:12],
        "strongest_localization_candidates": particle_candidates[:12],
        "causal_triplet_count": len(triplet_rows),
        "interpretation": {
            "established": [
                "the first L changes the relation field from rank one to rank two",
                "all comparable pre-L Q transitions are projectively vertical in the normalized relation field",
                "the first comparable post-L Q transition is projectively nontrivial",
                "the post-L residual is concentrated primarily on cross-layer relations",
                "the declared two-coordinate first-L layer embedding has positive metric entries and nonzero antisymmetric curvature",
            ],
            "not_established": [
                "no output is declared to be light",
                "no photon dispersion law is established by this finite probe",
                "no particle identity or worldline is established by localization alone",
                "causal index is dependency order and is not identified with physical time",
            ],
        },
    }

    write_csv(output / "state_geometry.csv", state_rows)
    write_csv(output / "transition_qgt_metrics.csv", transition_rows)
    if relation_rows:
        write_csv(output / "relation_residuals.csv", relation_rows)
    if triplet_rows:
        write_csv(output / "causal_bargmann_triplets.csv", triplet_rows)
    with (output / "summary.json").open("w", encoding="utf-8") as handle:
        json.dump(summary, handle, indent=2, sort_keys=True, allow_nan=False)
        handle.write("\n")
    with (output / "first_l_exact_points.txt").open("w", encoding="utf-8") as handle:
        handle.write("completed_layer_0\n")
        for index, point in enumerate(first_l_state.completed[0]):
            handle.write(f"{index}\t{point.exact_text()}\n")
        handle.write("active_layer_1\n")
        for index, point in enumerate(first_l_state.active):
            handle.write(f"{index}\t{point.exact_text()}\n")
        handle.write("post_l_b_active_layer_1\n")
        for index, point in enumerate(post_l_b_state.active):
            handle.write(f"{index}\t{point.exact_text()}\n")
        handle.write("post_l_q_active_layer_1\n")
        for index, point in enumerate(post_l_q_state.active):
            handle.write(f"{index}\t{point.exact_text()}\n")
    return summary


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ticks", type=int, default=103)
    parser.add_argument("--output", type=Path, default=Path("results"))
    args = parser.parse_args()
    if args.ticks < 17:
        parser.error("--ticks must be at least 17")
    summary = run_probe(args.ticks, args.output)
    print(json.dumps(summary, indent=2, sort_keys=True, allow_nan=False))
    return 0 if summary["all_gates_pass"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
