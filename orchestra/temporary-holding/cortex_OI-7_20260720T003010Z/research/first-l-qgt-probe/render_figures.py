#!/usr/bin/env python3
from __future__ import annotations

import argparse
import csv
import importlib.util
import json
import math
import sys
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np


def load_oracle(root: Path):
    spec = importlib.util.spec_from_file_location("first_l_qgt_oracle", root / "exact_oracle.py")
    if spec is None or spec.loader is None:
        raise RuntimeError("unable to load exact oracle")
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    spec.loader.exec_module(module)
    return module


def read_csv(path: Path) -> list[dict[str, str]]:
    with path.open(newline="", encoding="utf-8") as handle:
        return list(csv.DictReader(handle))


def save(path: Path) -> None:
    plt.tight_layout()
    plt.savefig(path, dpi=180, bbox_inches="tight")
    plt.close()


def relation_state(oracle, ticks: int):
    state = oracle.ExactOrthadState.initial()
    for _ in range(ticks):
        state.tick()
    return state


def plot_state_points(state, path: Path, title: str) -> None:
    plt.figure(figsize=(7.4, 7.4))
    layers = state.layers
    for layer_index, layer in enumerate(layers):
        values = [point.to_complex() for point in layer]
        x = [value.real for value in values]
        y = [value.imag for value in values]
        plt.plot(x, y, marker="o", linewidth=1.2, label=f"layer {layer_index}")
        for point_index, value in enumerate(values):
            plt.annotate(
                f"{layer_index}:{point_index}",
                (value.real, value.imag),
                xytext=(4, 4),
                textcoords="offset points",
                fontsize=7,
            )
    plt.axhline(0.0, linewidth=0.7)
    plt.axvline(0.0, linewidth=0.7)
    plt.gca().set_aspect("equal", adjustable="box")
    plt.xlabel("relation-value real component")
    plt.ylabel("relation-value imaginary component")
    plt.title(title)
    plt.legend()
    save(path)


def plot_relation_rank(rows: list[dict[str, str]], path: Path) -> None:
    indexes = np.array([int(row["causal_index"]) for row in rows])
    major = np.array([float(row["relation_lambda_max"]) for row in rows])
    minor = np.array([float(row["relation_lambda_min"]) for row in rows])
    plt.figure(figsize=(9.0, 5.0))
    plt.semilogy(indexes, np.maximum(major, 1e-18), label="major relation covariance eigenvalue")
    plt.semilogy(indexes, np.maximum(minor, 1e-18), label="minor relation covariance eigenvalue")
    plt.axvline(15, linestyle="--", label="first L")
    plt.xlim(0, 45)
    plt.xlabel("causal transition index")
    plt.ylabel("eigenvalue")
    plt.title("The relation field gains a second nonzero direction at the first L")
    plt.legend()
    save(path)


def plot_q_distance(rows: list[dict[str, str]], path: Path) -> None:
    q_rows = [
        row
        for row in rows
        if row["primitive"] == "Q" and row["comparable"] == "True"
    ]
    indexes = [int(row["to_causal_index"]) for row in q_rows]
    distances = [float(row["chordal_distance"]) for row in q_rows]
    plt.figure(figsize=(9.0, 5.0))
    plt.plot(indexes, distances, marker="o", linewidth=1.0)
    plt.axvline(15, linestyle="--", label="first L")
    plt.xlabel("causal transition index")
    plt.ylabel("projective chordal distance of relation field")
    plt.title("Q is projectively vertical before L and nontrivial after L")
    plt.legend()
    save(path)


def plot_cross_residual(rows: list[dict[str, str]], path: Path) -> dict[str, object]:
    selected = [
        row
        for row in rows
        if row["from_causal_index"] == "16"
        and row["to_causal_index"] == "17"
        and row["source_layer"] == "0"
        and row["target_layer"] == "1"
    ]
    if not selected:
        raise RuntimeError("first post-L Q cross residual not found")
    source_count = max(int(row["source_point"]) for row in selected) + 1
    target_count = max(int(row["target_point"]) for row in selected) + 1
    matrix = np.zeros((source_count, target_count), dtype=np.complex128)
    for row in selected:
        matrix[int(row["source_point"]), int(row["target_point"])] = complex(
            float(row["residual_real"]), float(row["residual_imag"])
        )
    singular_values = np.linalg.svd(matrix, compute_uv=False)
    energy = singular_values**2
    fractions = energy / energy.sum()
    plt.figure(figsize=(7.2, 6.0))
    image = plt.imshow(np.abs(matrix) ** 2, origin="lower", aspect="auto")
    plt.colorbar(image, label="phase-aligned residual energy")
    plt.xlabel("active-layer point")
    plt.ylabel("completed-layer point")
    plt.title("First post-L Q residual on directed completed-to-active relations")
    save(path)
    return {
        "singular_values": singular_values.tolist(),
        "singular_energy_fractions": fractions.tolist(),
    }


def plot_residual_classes(rows: list[dict[str, str]], path: Path) -> None:
    q_rows = [
        row
        for row in rows
        if row["primitive"] == "Q"
        and row["comparable"] == "True"
        and int(row["domain_before"]) >= 1
    ]
    indexes = np.array([int(row["to_causal_index"]) for row in q_rows])
    completed = np.array([float(row["within_completed_fraction"]) for row in q_rows])
    active = np.array([float(row["within_active_fraction"]) for row in q_rows])
    cross = np.array([float(row["cross_fraction"]) for row in q_rows])
    plt.figure(figsize=(9.0, 5.0))
    plt.stackplot(indexes, completed, active, cross, labels=["within completed", "within active", "cross layer"])
    plt.xlabel("causal transition index")
    plt.ylabel("fraction of phase-aligned residual energy")
    plt.title("Post-L Q burden is carried mainly by cross-layer relations")
    plt.legend(loc="upper right")
    save(path)


def plot_qgt(summary: dict[str, object], path: Path) -> None:
    qgt = summary["qgt_candidate"]
    matrix = np.array(
        [
            [float(qgt["g_cc"]), float(qgt["imag_q_cphi"])],
            [-float(qgt["imag_q_cphi"]), float(qgt["g_phiphi"])],
        ]
    )
    plt.figure(figsize=(6.2, 5.2))
    image = plt.imshow(matrix, aspect="equal")
    plt.colorbar(image, label="coefficient")
    for row in range(2):
        for column in range(2):
            plt.text(column, row, f"{matrix[row, column]:.9f}", ha="center", va="center")
    plt.xticks([0, 1], ["refinement c", "relative phase φ"])
    plt.yticks([0, 1], ["refinement c", "relative phase φ"])
    plt.title("First-L two-coordinate QGT candidate coefficients")
    save(path)


def plot_localization(rows: list[dict[str, str]], path: Path) -> None:
    q_rows = [
        row
        for row in rows
        if row["primitive"] == "Q"
        and row["comparable"] == "True"
        and float(row["aligned_residual_ratio"]) > 1e-20
    ]
    indexes = [int(row["to_causal_index"]) for row in q_rows]
    support = [float(row["effective_residual_support"]) for row in q_rows]
    plt.figure(figsize=(9.0, 5.0))
    plt.plot(indexes, support, marker="o", linewidth=1.0)
    plt.axvline(15, linestyle="--", label="first L")
    plt.xlabel("causal transition index")
    plt.ylabel("effective relation support 1/IPR")
    plt.title("Residual localization search across Q transitions")
    plt.legend()
    save(path)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--results", type=Path)
    parser.add_argument("--figures", type=Path)
    args = parser.parse_args()
    root = args.root.resolve()
    results = (args.results or root / "results").resolve()
    figures = (args.figures or root / "figures").resolve()
    figures.mkdir(parents=True, exist_ok=True)
    oracle = load_oracle(root)
    state_rows = read_csv(results / "state_geometry.csv")
    transition_rows = read_csv(results / "transition_qgt_metrics.csv")
    residual_rows = read_csv(results / "relation_residuals.csv")
    with (results / "summary.json").open(encoding="utf-8") as handle:
        summary = json.load(handle)

    plot_state_points(
        relation_state(oracle, 14),
        figures / "01_pre_l_relation_geometry.png",
        "Immediately before the first L: one relation direction",
    )
    plot_state_points(
        relation_state(oracle, 15),
        figures / "02_first_l_relation_geometry.png",
        "At the first L: retained and active layers span two directions",
    )
    plot_relation_rank(state_rows, figures / "03_relation_rank_transition.png")
    plot_q_distance(transition_rows, figures / "04_q_projective_distance.png")
    mode_summary = plot_cross_residual(
        residual_rows, figures / "05_first_post_l_q_cross_residual.png"
    )
    plot_residual_classes(transition_rows, figures / "06_q_residual_class_fractions.png")
    plot_qgt(summary, figures / "07_first_l_qgt_candidate.png")
    plot_localization(transition_rows, figures / "08_residual_localization_search.png")
    with (results / "cross_residual_mode_summary.json").open("w", encoding="utf-8") as handle:
        json.dump(mode_summary, handle, indent=2, sort_keys=True)
        handle.write("\n")
    print(json.dumps(mode_summary, indent=2, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
