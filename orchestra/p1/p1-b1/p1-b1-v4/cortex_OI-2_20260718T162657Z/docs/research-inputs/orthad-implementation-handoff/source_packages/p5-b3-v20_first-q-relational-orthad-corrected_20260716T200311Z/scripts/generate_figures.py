from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np

OUT = Path(__file__).resolve().parents[1] / "figures"
OUT.mkdir(parents=True, exist_ok=True)

def save(name):
    plt.tight_layout()
    plt.savefig(OUT / name, dpi=180)
    plt.close()

# V20Q002
fig, ax = plt.subplots()
ax.scatter([0, 0.5, 1], [0, 0, 0], s=90, label="P1 carrier")
ax.scatter([0, 0, 0], [0, 0.5, 1], s=90, label="P2 carrier")
for x, y in zip([0, 0.5, 1], [0, 0.5, 1]):
    ax.annotate("", xy=(0, y), xytext=(x, 0), arrowprops={"arrowstyle": "->"})
ax.set_xlabel("real coordinate")
ax.set_ylabel("imaginary coordinate")
ax.set_title("V20Q002: whole active P1 sector transported by Q")
ax.legend()
save("V20Q002_whole_active_transport.png")

# V20Q003
fig, ax = plt.subplots()
ax.scatter([0, 0, 0], [0, 0.5, 1], s=100)
ax.annotate("", xy=(0, 0.5), xytext=(0, 0), arrowprops={"arrowstyle": "->"})
ax.annotate("", xy=(0, 1), xytext=(0, 0.5), arrowprops={"arrowstyle": "->"})
ax.annotate("", xy=(0.06, 1), xytext=(0.06, 0), arrowprops={"arrowstyle": "->"})
for y, label in zip([0, 0.5, 1], ["0", "i/2", "i"]):
    ax.text(0.1, y, label, va="center")
ax.set_title("V20Q003: exact transported relation P2")
ax.set_xlabel("real coordinate")
ax.set_ylabel("imaginary coordinate")
save("V20Q003_P2.png")

# V20Q004
fig, ax = plt.subplots()
ax.plot([0, 0, 0], [0, 0.5, 1], marker="o")
ax.plot([0.3, 0.3, 0.3], [0, 0.5, 1], marker="o")
for y in [0, 0.5, 1]:
    ax.annotate("", xy=(0.3, y), xytext=(0, y), arrowprops={"arrowstyle": "->"})
ax.set_axis_off()
ax.set_title("V20Q004: plus-chart commuting square")
save("V20Q004_plus_commuting.png")

# V20Q005
fig, ax = plt.subplots()
ax.scatter([0, 0, 0], [0, 0.5, 1], s=90)
ax.scatter([0.3, 0.3, 0.3], [1, 0.5, 0], s=90)
for y1, y2 in zip([0, 0.5, 1], [1, 0.5, 0]):
    ax.annotate("", xy=(0.3, y2), xytext=(0, y1), arrowprops={"arrowstyle": "->"})
ax.set_axis_off()
ax.set_title("V20Q005: minus-chart commuting square")
save("V20Q005_minus_commuting.png")

# V20Q006
fig, ax = plt.subplots()
ax.scatter([0, 0, 0], [0, 0.5, 1], s=100)
ax.annotate("", xy=(0, 1), xytext=(0, 0), arrowprops={"arrowstyle": "<->"})
ax.annotate("", xy=(0.08, 0.5), xytext=(-0.08, 0.5), arrowprops={"arrowstyle": "<->"})
for y, label in zip([0, 0.5, 1], ["0", "i/2", "i"]):
    ax.text(0.1, y, label, va="center")
ax.set_axis_off()
ax.set_title("V20Q006: both typed transfers")
save("V20Q006_transfers.png")

# V20Q007
fig, ax = plt.subplots()
points = {"P1+": (0, 1), "P1-": (1, 1), "P2+": (0, 0), "P2-": (1, 0)}
for label, (x, y) in points.items():
    ax.scatter([x], [y], s=100)
    ax.text(x, y + 0.08, label, ha="center")
ax.annotate("", xy=points["P1-"], xytext=points["P1+"], arrowprops={"arrowstyle": "->"})
ax.annotate("", xy=points["P2-"], xytext=points["P2+"], arrowprops={"arrowstyle": "->"})
ax.annotate("", xy=points["P2+"], xytext=points["P1+"], arrowprops={"arrowstyle": "->"})
ax.annotate("", xy=points["P2-"], xytext=points["P1-"], arrowprops={"arrowstyle": "->"})
ax.text(0.5, 0.5, "exact mismatch = 0", ha="center")
ax.set_axis_off()
ax.set_title("V20Q007: transfer naturality")
save("V20Q007_naturality.png")

# V20Q008
fig, ax = plt.subplots()
labels = ["determinations", "edges", "directions"]
x = np.arange(len(labels))
ax.plot(x, [3, 3, 1], marker="o", label="before Q")
ax.plot(x, [3, 3, 1], marker="o", label="after Q")
ax.set_xticks(x, labels)
ax.set_ylabel("count")
ax.set_title("V20Q008: retained relational resolution")
ax.legend()
save("V20Q008_retention.png")

# V20Q009
fig, ax = plt.subplots()
ax.bar(["lawful output", "corrupted output", "difference"], [3, 2, 1])
ax.set_ylabel("edge count")
ax.set_title("V20Q009: actual-prior dependence")
save("V20Q009_corrupted_prior.png")

# V20Q010
fig, ax = plt.subplots()
ax.bar(["stale minus", "inverse-Q minus"], [4, 4])
ax.set_ylabel("carrier symmetric-difference count")
ax.set_title("V20Q010: split-chart controls")
save("V20Q010_same_primitive.png")

# V20Q011
fig, ax = plt.subplots()
ax.bar(["Q closure failures", "transfer-square mismatches"], [2, 0])
ax.set_ylabel("count")
ax.set_title("V20Q011: primitive Q is not the transfer")
save("V20Q011_Q_not_transfer.png")
