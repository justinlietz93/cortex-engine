from __future__ import annotations

import importlib.util
import sys
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "src" / "first_l_hierarchical_relation_grid.py"
spec = importlib.util.spec_from_file_location("v21model", SOURCE)
model = importlib.util.module_from_spec(spec)
sys.modules[spec.name] = model
assert spec.loader is not None
spec.loader.exec_module(model)
result = model.calculate()
OUT = ROOT / "figures"
OUT.mkdir(exist_ok=True)


def save(name: str) -> None:
    plt.tight_layout()
    plt.savefig(OUT / name, dpi=180)
    plt.close()


def imag_value(text: str) -> float:
    if text == "0":
        return 0.0
    if text == "i":
        return 1.0
    if text == "-i":
        return -1.0
    if text.endswith("*i"):
        return float(eval(text[:-2], {"__builtins__": {}}, {}))
    return 0.0

# V21L001: capacity and product along exact path.
trace = result["primitive_trace"]
x = np.arange(len(trace))
capacities = [row["before"]["capacity"] for row in trace]
products = []
for row in trace:
    before = row["before"]
    if row["primitive"] == "B" and before["k"] == before["phase_positions"] - 1:
        products.append(before["q"][0] * before["q"][1])
    else:
        products.append(before["next_pair"][0] * before["next_pair"][1])
fig, ax = plt.subplots()
ax.plot(x, capacities, marker="o", label="current capacity")
ax.plot(x, products, marker="s", label="tested product")
ax.set_yscale("log")
ax.set_xticks(x, [row["primitive"] for row in trace])
ax.set_xlabel("selected primitive from Xi2 to first L")
ax.set_ylabel("exact integer value, logarithmic scale")
ax.set_title("V21L001: strict B > Q > L selection path")
ax.legend()
save("V21L001_primitive_path.png")

# V21L002: a representative repeated Q transport.
fig, ax = plt.subplots()
pre = [0.0, 0.5, 1.0]
ax.scatter(pre, [0, 0, 0], s=90, label="before Q")
ax.scatter([0, 0, 0], pre, s=90, label="after Q")
for value in pre:
    ax.annotate("", xy=(0, value), xytext=(value, 0), arrowprops={"arrowstyle": "->"})
ax.set_xlabel("real coordinate")
ax.set_ylabel("imaginary coordinate")
ax.set_title("V21L002: repeated pre-L Q transports the whole active chain")
ax.legend()
save("V21L002_repeated_Q.png")

# V21L003: active determination magnitude after each B.
b_rows = [row for row in trace if row["primitive"] == "B"]
fig, ax = plt.subplots()
ax.plot(np.arange(len(b_rows)), [abs(imag_value(row["after_active"])) or abs(float(eval(row["after_active"], {"__builtins__": {}}, {}))) for row in b_rows], marker="o")
ax.set_yscale("log")
ax.set_xticks(np.arange(len(b_rows)), [row["after"]["word"].count("B") for row in b_rows])
ax.set_xlabel("cumulative B count")
ax.set_ylabel("active determination magnitude")
ax.set_title("V21L003: each B inserts a smaller actual successor of zero")
save("V21L003_B_insertions.png")

# V21L004: completed old chain.
old_points = result["completed_old"]["points"]
fig, ax = plt.subplots()
y = [imag_value(point) for point in old_points]
ax.scatter(np.zeros(len(y)), y, s=85)
for lower, upper in zip(y[:-1], y[1:]):
    ax.annotate("", xy=(0, upper), xytext=(0, lower), arrowprops={"arrowstyle": "->"})
for value, label in zip(y, old_points):
    ax.text(0.04, value, label, va="center", fontsize=8)
ax.set_xlabel("real coordinate")
ax.set_ylabel("imaginary coordinate")
ax.set_title("V21L004: completed eleven-point Domain-0 relation")
save("V21L004_completed_old_chain.png")

# V21L005: old and new axes at L.
fig, ax = plt.subplots()
ax.plot(np.zeros(len(y)), y, marker="o", label="retained old axis")
ax.plot([0, 1], [0, 0], marker="o", label="new unmutated axis")
ax.set_xlabel("new-axis coordinate")
ax.set_ylabel("old-axis imaginary coordinate")
ax.set_title("V21L005: L retains one axis and opens one new pointed axis")
ax.legend()
save("V21L005_L_axis_extension.png")

# V21L006: exact four-block counts.
counts = result["first_L_grid"]["block_counts"]
mat = np.array([[counts["old_old"], counts["old_new"]], [counts["new_old"], counts["new_new"]]])
fig, ax = plt.subplots()
im = ax.imshow(mat)
for i in range(2):
    for j in range(2):
        ax.text(j, i, str(mat[i, j]), ha="center", va="center")
ax.set_xticks([0, 1], ["old slot", "new slot"])
ax.set_yticks([0, 1], ["old slot", "new slot"])
ax.set_title("V21L006: first-L typed relation-grid component sizes")
fig.colorbar(im, ax=ax, label="relation/placement count")
save("V21L006_four_block_grid.png")

# V21L007: plus/minus chart permutations on the two factors.
old_n = len(result["completed_old"]["points"])
new_n = len(result["first_L_grid"]["active"]["points"])
plus = np.eye(old_n + new_n)
minus = np.zeros_like(plus)
for idx in range(old_n):
    minus[old_n - 1 - idx, idx] = 1
for idx in range(new_n):
    minus[old_n + new_n - 1 - idx, old_n + idx] = 1
fig, ax = plt.subplots()
ax.imshow(minus - plus)
ax.axvline(old_n - 0.5)
ax.axhline(old_n - 0.5)
ax.set_xlabel("input index")
ax.set_ylabel("output index")
ax.set_title("V21L007: minus chart relative to plus chart, factorwise")
save("V21L007_chart_extension.png")

# V21L008: transfer map on old and active factor indices.
fig, ax = plt.subplots()
old_idx = np.arange(old_n)
active_idx = np.arange(new_n)
ax.plot(old_idx, old_n - 1 - old_idx, marker="o", label="old factor transfer")
ax.plot(active_idx, new_n - 1 - active_idx, marker="s", label="new factor transfer")
ax.set_xlabel("plus-chart index")
ax.set_ylabel("minus-chart index")
ax.set_title("V21L008: both directed transfers use factorwise order reversal")
ax.legend()
save("V21L008_transfers.png")

# V21L009: exact embedding/recovery residuals.
residuals = [
    result["first_L_grid"]["old_point_recovery_residual"],
    result["first_L_grid"]["old_edge_recovery_residual"],
    result["first_L_grid"]["transfer_square_residual"],
    result["first_L_grid"]["transfer_block_naturality_residual"],
]
fig, ax = plt.subplots()
ax.bar(["points", "edges", "transfer square", "block naturality"], residuals)
ax.set_ylabel("exact residual")
ax.set_title("V21L009: old embedding/recovery and chart-transfer identities")
ax.tick_params(axis="x", rotation=20)
save("V21L009_recovery.png")

# V21L010: post-L B insertion.
fig, ax = plt.subplots()
ax.scatter([0, 1], [0, 0], s=95, label="before B")
ax.scatter([0, 55 / 144, 1], [0.15, 0.15, 0.15], s=95, label="after B")
for value, label in zip([0, 55 / 144, 1], ["0", "55/144", "1"]):
    ax.text(value, 0.21, label, ha="center")
ax.set_xlabel("new active-axis relation coordinate")
ax.set_yticks([])
ax.set_title("V21L010: first post-L B mutates only the active axis")
ax.legend()
save("V21L010_post_L_B.png")

# V21L011: post-L Q rotation with old axis fixed.
fig, ax = plt.subplots()
ax.plot(np.zeros(len(y)), y, marker="o", label="old axis unchanged")
ax.plot([0, 0, 0], [0, 55 / 144, 1], marker="s", label="active axis after Q")
ax.set_xlabel("real coordinate")
ax.set_ylabel("imaginary coordinate")
ax.set_title("V21L011: post-L Q rotates only the active layer")
ax.legend()
save("V21L011_post_L_Q.png")

# V21L012: negative controls.
controls = result["controls"]
fig, ax = plt.subplots()
ax.bar(
    ["corrupt old", "missing mixed", "rotate old", "vary prior"],
    [
        controls["corrupted_old_recovery_difference"],
        controls["missing_mixed_residual"],
        controls["wrong_old_Q_residual"],
        controls["lawful_prior_state_output_difference"],
    ],
)
ax.set_ylabel("computed nonzero discrimination")
ax.set_title("V21L012: regeneration, omission, and old-layer mutation are rejected")
ax.tick_params(axis="x", rotation=18)
save("V21L012_negative_controls.png")

# V21L013: dependency graph represented by cumulative earned components.
stages = ["path", "old relation", "new seed", "four blocks", "charts", "transfers", "post-L B", "post-L Q"]
counts_stage = [1, 4, 5, 9, 13, 17, 21, 25]
fig, ax = plt.subplots()
ax.step(np.arange(len(stages)), counts_stage, where="mid", marker="o")
ax.set_xticks(np.arange(len(stages)), stages, rotation=25, ha="right")
ax.set_ylabel("cumulative exact checks satisfied")
ax.set_title("V21L013: dependency-ordered first-L construction")
save("V21L013_dependency_order.png")

# V21L014: hierarchy projection.
rows = result["hierarchy_projection"]
fig, ax = plt.subplots()
ax.plot([row["A"] for row in rows], [row["layer_count"] for row in rows], marker="o", label="retained layer count")
ax.plot([row["A"] for row in rows], [row["one_plus_log2_ratio"] for row in rows], marker="s", label="1 + log2(N_A/N_0)")
ax.set_xlabel("domain counter A")
ax.set_ylabel("hierarchy level count")
ax.set_title("V21L014: exact discrete logarithmic hierarchy projection")
ax.legend()
save("V21L014_CF03_hierarchy.png")

# V21L015: old layer conservation.
conservation = result["conservation_trace"]
fig, ax = plt.subplots()
for key, label in [("old_points", "old points"), ("old_edges", "old edges"), ("old_minus_map_entries", "old chart entries")]:
    ax.plot([row["state"] for row in conservation], [row[key] for row in conservation], marker="o", label=label)
ax.set_ylabel("retained count")
ax.set_title("V21L015: old-layer readout is exactly conserved")
ax.legend()
save("V21L015_discrete_conservation.png")

# V21L016: CF15 conditional projection requirements.
requirements = ["discrete Diff=0", "transported readout", "zero-cost projector", "charge/current ID"]
available = [1, 1, 0, 0]
fig, ax = plt.subplots()
ax.bar(requirements, available)
ax.set_ylim(0, 1.2)
ax.set_ylabel("derived at current scope")
ax.set_title("V21L016: CF15 match has the discrete ancestor but needs a projector")
ax.tick_params(axis="x", rotation=22)
save("V21L016_CF15_projection.png")

# V21L017: CF14 requirements.
requirements = ["retained path", "cost density", "endpoint fixing", "first variation"]
available = [0, 0, 0, 0]
fig, ax = plt.subplots()
ax.bar(requirements, available)
ax.set_ylim(0, 1.2)
ax.set_ylabel("derived at current scope")
ax.set_title("V21L017: CF14 action data are not generated by first L")
ax.tick_params(axis="x", rotation=20)
save("V21L017_CF14_boundary.png")

# V21L018: Branch 1 classification matrix.
classes = ["literal chart", "chart support", "boundary readout", "recurrence constraint", "no bridge"]
criteria = np.array([
    [0, 0, 0],
    [0, 0, 0],
    [1, 1, 0],
    [1, 1, 1],
    [0, 0, 0],
])
fig, ax = plt.subplots()
im = ax.imshow(criteria)
ax.set_xticks([0, 1, 2], ["custody map", "oriented pair", "Orthad constraint"])
ax.set_yticks(np.arange(len(classes)), classes)
ax.set_title("V21L018: strongest supported Branch 1 classification")
for i in range(criteria.shape[0]):
    for j in range(criteria.shape[1]):
        ax.text(j, i, str(criteria[i, j]), ha="center", va="center")
fig.colorbar(im, ax=ax, label="source-supported component")
save("V21L018_Branch1_classification.png")

# V21L019: active projection fibers with hidden old histories.
fig, ax = plt.subplots()
ax.scatter([0, 0], [0, 1], s=120, label="complete states with different old layers")
ax.scatter([1], [0.5], s=120, label="same active-only projection")
for y0 in [0, 1]:
    ax.annotate("", xy=(1, 0.5), xytext=(0, y0), arrowprops={"arrowstyle": "->"})
ax.set_xticks([0, 1], ["complete retained state", "active-only readout"])
ax.set_yticks([])
ax.set_title("V21L019: forgetting the old layer creates hidden-return burden")
ax.legend()
save("V21L019_CF18_hidden_return.png")

# V21L020: source role distance.
roles = ["active rules", "v19/v20 accepted", "CF000/QBL support", "CF03/15/18 projections", "CF19 historical"]
distance = [0, 0, 1, 2, 3]
fig, ax = plt.subplots()
ax.barh(roles, distance)
ax.set_xlabel("distance from retained recurrence authority")
ax.set_title("V21L020: CF19 remains historical provenance")
save("V21L020_CF19_role.png")

print(f"generated {len(list(OUT.glob('*.png')))} figures")
