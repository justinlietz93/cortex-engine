#!/usr/bin/env python3
"""Publication figures for the native_color_singlet_composites bundle, v3.

Data-driven from results/*.json and results/*.csv. Every figure passes a
hard text-audit gate before saving: no overlapping text bounding boxes,
no text clipped by the canvas. The build exits nonzero on any violation.

Usage:
    python make_publication_figures.py --bundle <bundle_dir> --out <out_dir>
"""

import argparse
import csv
import json
import sys
from pathlib import Path

import matplotlib as mpl
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch

BLUE = "#0072B2"
VERMILION = "#D55E00"
TEAL = "#009E73"
INK = "#1a1a1a"
GRAY = "#6e6e6e"
LIGHT = "#c8c8c8"
FAINT = "#e9e9e9"

FIGW = 7.2
DPI = 300

mpl.rcParams.update({
    "font.family": "DejaVu Sans",
    "font.size": 9,
    "axes.titlesize": 10,
    "axes.labelsize": 9,
    "xtick.labelsize": 8.5,
    "ytick.labelsize": 8.5,
    "axes.linewidth": 0.7,
    "axes.edgecolor": INK,
    "axes.labelcolor": INK,
    "text.color": INK,
    "xtick.color": INK,
    "ytick.color": INK,
    "xtick.direction": "out",
    "ytick.direction": "out",
    "axes.spines.top": False,
    "axes.spines.right": False,
    "legend.frameon": False,
    "savefig.dpi": DPI,
    "savefig.facecolor": "white",
    "figure.facecolor": "white",
})

AUDIT_FAILURES = []


def audit_and_save(fig, path):
    """Hard gate: reject overlapping or clipped text, then save."""
    fig.canvas.draw()
    renderer = fig.canvas.get_renderer()
    undrawn = set()
    for ax in fig.axes:
        xlo, xhi = sorted(ax.get_xlim())
        ylo, yhi = sorted(ax.get_ylim())
        for t in ax.get_xticklabels(which="both"):
            if not ax.axison or not (xlo <= t.get_position()[0] <= xhi):
                undrawn.add(id(t))
        for t in ax.get_yticklabels(which="both"):
            if not ax.axison or not (ylo <= t.get_position()[1] <= yhi):
                undrawn.add(id(t))
    texts = []
    for artist in fig.findobj(mpl.text.Text):
        s = artist.get_text().strip()
        if not s or not artist.get_visible() or id(artist) in undrawn:
            continue
        bb = artist.get_window_extent(renderer)
        if bb.width <= 0 or bb.height <= 0:
            continue
        texts.append((s, bb))

    problems = []
    w, h = fig.canvas.get_width_height()
    for s, bb in texts:
        if bb.x0 < -0.5 or bb.y0 < -0.5 or bb.x1 > w + 0.5 or bb.y1 > h + 0.5:
            problems.append(f"CLIPPED: {s[:48]!r}")
    for i in range(len(texts)):
        for j in range(i + 1, len(texts)):
            s1, b1 = texts[i]
            s2, b2 = texts[j]
            iw = min(b1.x1, b2.x1) - max(b1.x0, b2.x0)
            ih = min(b1.y1, b2.y1) - max(b1.y0, b2.y0)
            if iw > 1.5 and ih > 1.5:
                problems.append(f"OVERLAP: {s1[:36]!r} <-> {s2[:36]!r}")

    # annotation leader lines must not cross unrelated text
    for artist in fig.findobj(mpl.text.Annotation):
        if artist.arrow_patch is None or not artist.get_visible():
            continue
        s_own = artist.get_text().strip()
        own_bb = artist.get_window_extent(renderer)
        ax = artist.axes
        tip = ax.transData.transform(artist.xy)
        tail = np.array([(own_bb.x0 + own_bb.x1) / 2,
                         (own_bb.y0 + own_bb.y1) / 2])
        pts = tip + np.linspace(0, 1, 60)[:, None] * (tail - tip)
        for s, bb in texts:
            if s == s_own:
                continue
            hit = np.any((pts[:, 0] > bb.x0) & (pts[:, 0] < bb.x1)
                         & (pts[:, 1] > bb.y0) & (pts[:, 1] < bb.y1))
            if hit:
                problems.append(
                    f"LEADER-CROSS: {s_own[:32]!r} arrow crosses "
                    f"{s[:32]!r}")

    if problems:
        AUDIT_FAILURES.append((path.name, problems))
        for p in problems:
            print(f"  [FAIL {path.name}] {p}")
    fig.savefig(path)
    plt.close(fig)


def load_bundle(bundle: Path):
    with open(bundle / "results" / "summary.json") as f:
        summary = json.load(f)
    with open(bundle / "results" / "meson_flux_networks.csv", newline="") as f:
        meson_flux = list(csv.DictReader(f))
    with open(bundle / "results" / "baryon_flux_networks.csv", newline="") as f:
        baryon_flux = list(csv.DictReader(f))
    return summary, meson_flux, baryon_flux


def spectrum_points(spectrum):
    vals = []
    for k, mult in spectrum.items():
        vals.extend([float(k)] * int(mult))
    return np.sort(np.array(vals))


# ---------------------------------------------------------------- figs 01/02
def fig_casimir(spectrum, level_labels, singlet_dx, note, title, path, ymax):
    eig = spectrum_points(spectrum)
    idx = np.arange(1, len(eig) + 1)
    singlet = eig == 0.0

    fig, ax = plt.subplots(figsize=(FIGW, 3.4), layout="constrained")
    for level in sorted(set(eig)):
        ax.axhline(level, color=FAINT, lw=0.8, zorder=0)

    ax.scatter(idx[~singlet], eig[~singlet], s=26, facecolor="white",
               edgecolor=GRAY, lw=1.1, zorder=3)
    ax.scatter(idx[singlet], eig[singlet], s=60, facecolor=BLUE,
               edgecolor=BLUE, zorder=4)

    # singlet: adjacent label to the right of the point, on the level line
    ax.text(1 + singlet_dx, 0.0, "unique singlet — dim 1", ha="left",
            va="center", fontsize=8.5, color=BLUE, fontweight="bold",
            bbox=dict(fc="white", ec="none", pad=1.5), zorder=5)

    # higher levels: label above the group center
    for level, label in level_labels.items():
        members = idx[eig == level]
        ax.text(members.mean(), level + 0.45, label, ha="center",
                va="bottom", fontsize=8.5, color=GRAY)

    ax.text(0.985, 0.05, note, transform=ax.transAxes, ha="right",
            va="bottom", fontsize=8, color=INK,
            bbox=dict(boxstyle="round,pad=0.45", fc="white", ec=LIGHT,
                      lw=0.7))

    ax.set_xlabel("Eigenvalue index (sorted)")
    ax.set_ylabel("Total SU(3) quadratic Casimir $C_2$")
    ax.set_xlim(0.2, len(eig) + 0.8)
    ax.set_ylim(-0.55, ymax)
    ax.set_yticks(sorted(set(eig)))
    ax.xaxis.set_major_locator(mpl.ticker.MaxNLocator(integer=True))
    ax.set_title(title, loc="left", fontweight="bold", pad=10)
    audit_and_save(fig, path)


# ------------------------------------------------------------------- fig 03
def fig_gate_plane(summary, path):
    rgb_c = summary["baryon"]["negative_control_symmetric_rgb_casimir_expectation"]
    cf = 4.0 / 3.0

    fig, ax = plt.subplots(figsize=(FIGW, 3.9), layout="constrained")

    ax.axvspan(-0.35, 0.35, color=FAINT, zorder=0)
    ax.text(0, 6.9, "$Z_3$ center-neutral\n(triality gate)", ha="center",
            va="top", fontsize=8, color=GRAY)

    ax.axhline(0, color=BLUE, lw=1.1, zorder=1)
    ax.text(2.45, 0.16, "singlet gate: $C_2 = 0$", ha="right", va="bottom",
            fontsize=8, color=BLUE)

    ax.scatter([-0.07], [0], s=70, facecolor=BLUE, edgecolor=BLUE,
               marker="o", zorder=5)
    ax.scatter([0.07], [0], s=62, facecolor=BLUE, edgecolor=BLUE,
               marker="s", zorder=5)
    ax.annotate("meson $\\delta^a{}_b$ and baryon $\\epsilon_{abc}$\n"
                "pass both gates",
                xy=(0.09, 0.05), xytext=(0.45, 0.72), fontsize=8.5,
                color=BLUE, ha="left", va="bottom",
                arrowprops=dict(arrowstyle="-", color=BLUE, lw=0.8,
                                shrinkA=1, shrinkB=4))

    ax.scatter([0], [rgb_c], s=70, facecolor=VERMILION,
               edgecolor=VERMILION, marker="D", zorder=5)
    ax.annotate("symmetric RGB: center-neutral\nbut $C_2 = 6$ (decuplet) — "
                "not a singlet",
                xy=(0.05, rgb_c), xytext=(0.55, 5.15), fontsize=8.5,
                color=VERMILION, ha="left", va="bottom",
                arrowprops=dict(arrowstyle="-", color=VERMILION, lw=0.8,
                                shrinkA=1, shrinkB=5))

    ax.scatter([1, 2], [cf, cf], s=48, facecolor="white", edgecolor=GRAY,
               lw=1.2, zorder=5)
    ax.text(1, cf + 0.35, "quark ($t=1$)", ha="center", va="bottom",
            fontsize=8.5, color=GRAY)
    ax.text(2, cf + 0.35, "antiquark ($t=2$)", ha="center", va="bottom",
            fontsize=8.5, color=GRAY)
    ax.text(1.5, 3.3, "nonzero triality:\nno compact closure", ha="center",
            va="bottom", fontsize=8, color=GRAY, style="italic")

    ax.set_xlabel("$Z_3$ triality  $t$  (mod 3)")
    ax.set_ylabel("Total SU(3) Casimir expectation $\\langle C_2 \\rangle$")
    ax.set_xticks([0, 1, 2])
    ax.set_xlim(-0.55, 2.55)
    ax.set_ylim(-0.55, 7.1)
    ax.set_title("Center neutrality is necessary but not sufficient "
                 "for singlet closure", loc="left", fontweight="bold",
                 pad=10)
    audit_and_save(fig, path)


# ------------------------------------------------------------------- fig 04
def fig_flux_networks(summary, path):
    controls = {c["control"]: c for c in summary["flux"]["negative_controls"]}
    sq = controls["single_quark"]

    fig, ax = plt.subplots(figsize=(FIGW, 5.2), layout="constrained")
    ax.axis("off")
    ax.set_xlim(0, 14)
    ax.set_ylim(0, 12.3)

    nodes = np.arange(1, 13, dtype=float)

    def chain(y, interior_pairs, dashed_color=None):
        if dashed_color is None:
            for a, b in interior_pairs:
                ax.plot([a, b], [y, y], color=INK, lw=2.6,
                        solid_capstyle="round", zorder=2)
            for a, b in [(1, interior_pairs[0][0]),
                         (interior_pairs[-1][1], 12)]:
                ax.plot([a, b], [y, y], color=LIGHT, lw=1.0,
                        ls=(0, (2, 3)), zorder=1)
        else:
            ax.plot([1, 12], [y, y], color=dashed_color, lw=1.2,
                    ls=(0, (3, 3)), zorder=1)
        ax.scatter(nodes, np.full_like(nodes, y), s=16, facecolor="white",
                   edgecolor=GRAY, lw=0.9, zorder=3)

    def source(x, y, color, label):
        ax.scatter([x], [y], s=150, facecolor=color, edgecolor=INK,
                   lw=0.9, zorder=4)
        ax.text(x, y + 0.5, label, ha="center", va="bottom", fontsize=9.5,
                color=INK)

    ax.text(0.1, 12.15, "Only zero-total-burden sectors close compactly "
            "on the retained chain", fontsize=10, fontweight="bold",
            va="top")

    # --- meson band: header 10.6 / labels ~9.9 / chain 9.4 / caption 8.3
    ax.text(0.1, 10.6, "Meson  $q\\bar{q}$", fontsize=9.5,
            fontweight="bold", va="center")
    y = 9.4
    chain(y, [(3, 10)])
    source(3, y, "#9a9a9a", "$q$  ($+Q$)")
    source(10, y, "white", "$\\bar{q}$  ($-Q$)")
    ax.text(6.5, 8.3, "constant width-1 interior current, zero exterior "
            "current, Gauss-closed:  $F_M = C_F R$  "
            "($= \\sigma_C R$ calibrated)",
            ha="center", va="center", fontsize=8, color=INK)

    # --- baryon band: header 6.9 / labels ~6.2 / chain 5.7 / caption 4.6
    ax.text(0.1, 6.9, "Baryon  $qqq$", fontsize=9.5, fontweight="bold",
            va="center")
    y = 5.7
    chain(y, [(3, 6.5), (6.5, 10)])
    source(3, y, VERMILION, "$r$  ($Q_r$)")
    source(6.5, y, TEAL, "$g$  ($Q_g$)")
    source(10, y, BLUE, "$b$  ($Q_b$)")
    ax.text(4.75, y - 0.55, "$\\Vert J\\Vert^2 = C_F$", ha="center",
            va="top", fontsize=7.4, color=GRAY)
    ax.text(8.25, y - 0.55, "$\\Vert J\\Vert^2 = C_F$", ha="center",
            va="top", fontsize=7.4, color=GRAY)
    ax.text(6.5, 4.2, "center node closes exactly ($Q_r+Q_g+Q_b=0$):  "
            "$F_B = C_F(x_3-x_1)$, equal for all six $\\epsilon$ components",
            ha="center", va="center", fontsize=8, color=INK)

    # --- control band: header 2.8 / labels ~2.1 / chain 1.6 / caption 0.5
    ax.text(0.1, 2.8, "Negative control", fontsize=9.5, fontweight="bold",
            va="center", color=VERMILION)
    y = 1.6
    chain(y, [], dashed_color=VERMILION)
    source(6.5, y, "white", "$q$  (triality 1)")
    arrow = FancyArrowPatch((12, y), (13.1, y), arrowstyle="-|>",
                            mutation_scale=11, color=VERMILION, lw=1.2)
    ax.add_patch(arrow)
    ax.text(12.55, y + 0.5, "forced\nexterior flux", ha="center",
            va="bottom", fontsize=7.2, color=VERMILION)
    ax.text(6.5, 0.5, "no zero-exterior solution:  min Gauss residual "
            f"$= {sq['minimum_compact_gauss_residual']:.3f} > 0$  "
            "(two-quark and $rrr$ controls fail identically)",
            ha="center", va="center", fontsize=8, color=VERMILION)

    audit_and_save(fig, path)


# ------------------------------------------------------------------- fig 05
def fig_charges(summary, path):
    mesons = summary["charges"]["mesons"]
    baryons = summary["charges"]["baryons"]
    labels = ["$u\\bar{u}$", "$d\\bar{d}$", "$u\\bar{d}$", "$d\\bar{u}$",
              "$uuu$", "$uud$", "$udd$", "$ddd$"]
    values = [int(mesons[k]) for k in ("u_ubar", "d_dbar", "u_dbar",
                                       "d_ubar")]
    values += [int(baryons[k]) for k in ("uuu", "uud", "udd", "ddd")]
    x = np.arange(len(labels))
    protagonists = {5, 6}

    fig, ax = plt.subplots(figsize=(FIGW, 3.6), layout="constrained")
    colors = [BLUE if i in protagonists else "#b4b4b4" for i in range(8)]
    ax.bar(x, values, width=0.62, color=colors, zorder=3)
    ax.axhline(0, color=INK, lw=0.9, zorder=4)

    for i, v in enumerate(values):
        if v == 0:
            ax.scatter([i], [0], s=52, marker="o", facecolor=colors[i],
                       edgecolor=INK, lw=0.8, zorder=5)
        ax.text(i, v + (0.13 if v >= 0 else -0.13),
                f"{v:+d}" if v else "0", ha="center",
                va="bottom" if v >= 0 else "top", fontsize=8.5,
                fontweight="bold",
                color=BLUE if i in protagonists else INK, zorder=6)

    ax.annotate("proton charge\nchannel", xy=(5.15, 1.02),
                xytext=(6.05, 1.62), ha="left", va="bottom", fontsize=8,
                color=BLUE,
                arrowprops=dict(arrowstyle="-", color=BLUE, lw=0.8,
                                shrinkA=1, shrinkB=3))
    ax.annotate("neutron charge\nchannel", xy=(6.12, 0.06),
                xytext=(6.6, 0.62), ha="left", va="bottom", fontsize=8,
                color=BLUE,
                arrowprops=dict(arrowstyle="-", color=BLUE, lw=0.8,
                                shrinkA=1, shrinkB=3))

    ax.axvline(3.5, color=LIGHT, lw=0.9)
    ax.text(1.5, 2.62, "mesons — $\\delta^a{}_b$ tensor", ha="center",
            va="bottom", fontsize=8.5, color=GRAY)
    ax.text(5.8, 2.62, "baryons — $\\epsilon_{abc}$ tensor", ha="center",
            va="bottom", fontsize=8.5, color=GRAY)

    ax.set_xticks(x, labels)
    ax.set_ylabel("Electric charge ($e$)")
    ax.set_ylim(-1.55, 3.05)
    ax.set_yticks([-1, 0, 1, 2])
    ax.set_title("Exact first-generation color-singlet charge channels "
                 "include $uud$: +1 and $udd$: 0", loc="left",
                 fontweight="bold", pad=10)
    audit_and_save(fig, path)


# ------------------------------------------------------------------- fig 06
def fig_static_boundary(summary, meson_flux, baryon_flux, path):
    sigma_c = summary["flux"]["meson"]["sigma_C"]
    m_sep = np.array([float(r["separation"]) for r in meson_flux])
    m_cost = np.array([float(r["calibrated_cost"]) for r in meson_flux])

    spans = {}
    for r in baryon_flux:
        spans.setdefault(int(r["outer_span"]), []).append(
            (int(r["middle_position"]), float(r["calibrated_cost"])))

    fig, (axa, axb) = plt.subplots(1, 2, figsize=(FIGW, 3.7), sharey=True,
                                   layout="constrained")
    fig.suptitle("Linear tension confines the outer span but leaves the "
                 "baryon middle position flat", x=0.02, ha="left",
                 fontsize=10, fontweight="bold")

    axa.plot(m_sep, m_cost, color=BLUE, lw=1.5, marker="o", ms=4.5,
             zorder=3)
    axa.annotate("slope $= \\sigma_C = " + f"{sigma_c:.4f}$\n"
                 "$F_M = C_F R$ exactly",
                 xy=(6, m_cost[5]), xytext=(1.0, 10.4), fontsize=8.5,
                 color=BLUE, ha="left", va="bottom",
                 arrowprops=dict(arrowstyle="-", color=BLUE, lw=0.8,
                                 shrinkA=2, shrinkB=5))
    axa.set_xlabel("Endpoint separation $R$ (chain units)")
    axa.set_ylabel("Calibrated flux cost (native units)")
    axa.set_xticks(m_sep.astype(int))
    axa.set_title("a   meson: cost strictly increasing", loc="left",
                  fontsize=9)

    for span in sorted(spans):
        pts = sorted(spans[span])
        xs = [p[0] for p in pts]
        ys = [p[1] for p in pts]
        if len(xs) == 1:
            axb.scatter(xs, ys, s=18, facecolor=GRAY, edgecolor=GRAY,
                        zorder=3)
        else:
            axb.plot(xs, ys, color=GRAY, lw=1.4, marker="o", ms=3.5,
                     zorder=3)
        axb.text(xs[-1] + 0.25, ys[-1], f"span {span}", fontsize=7.4,
                 color=GRAY, va="center")
    axb.text(4.45, 4.4, "flat direction:\ncost depends only on the\n"
             "outer span, not on $x_2$", ha="left", va="center",
             fontsize=8.5, color=VERMILION)
    axb.set_xlabel("Middle-quark position $x_2$ (chain units)")
    axb.set_xlim(0.4, 9.3)
    axb.set_xticks(range(1, 8))
    axb.set_title("b   baryon at fixed outer span: flat in $x_2$",
                  loc="left", fontsize=9)
    audit_and_save(fig, path)


# ------------------------------------------------------------------- fig 07
def fig_dependency_map(path):
    layers = [
        ("Accepted native chain",
         "L220 endpoint triplet  ·  first-generation charges  ·  "
         "positive flux tension $\\sigma_C$",
         "closed — upstream", False),
        ("Exact color-singlet tensors",
         "meson $\\delta^a{}_b$ unique in $3\\otimes\\bar{3}$  ·  "
         "baryon $\\epsilon_{abc}$ unique in $3\\otimes 3\\otimes 3$  ·  "
         "$T_a|M\\rangle = T_a|B\\rangle = 0$",
         "closed — this package", False),
        ("Compact color support and charge channels",
         "Gauss-closed width-1 currents  ·  $uud$: +1, $udd$: 0  ·  "
         "attractive $uud + e^-$ Coulomb sign",
         "closed — this package", False),
        ("Open boundary to the first atom",
         "propagating $uud$ packet  ·  native mass and spin  ·  "
         "$\\alpha_{\\mathrm{native}}$  ·  coupled baryon–electron "
         "spectrum",
         "open", True),
    ]

    fig, ax = plt.subplots(figsize=(FIGW, 4.7), layout="constrained")
    ax.axis("off")
    ax.set_xlim(0, 10)
    ax.set_ylim(0, 10.6)

    box_w, box_h, x0 = 9.0, 1.55, 0.5
    ys = [8.55, 6.25, 3.95, 1.65]

    ax.text(0.0, 10.45, "Dependency chain from the retained engine to "
            "first atomic readiness", fontsize=10, fontweight="bold",
            va="top")

    for (head, body, status, is_open), y in zip(layers, ys):
        edge = VERMILION if is_open else INK
        face = "white" if is_open else "#f2f2f2"
        ls = (0, (4, 3)) if is_open else "solid"
        ax.add_patch(FancyBboxPatch(
            (x0, y - box_h / 2), box_w, box_h,
            boxstyle="round,pad=0.12,rounding_size=0.14",
            fc=face, ec=edge, lw=1.1, ls=ls, zorder=2))
        ax.text(x0 + 0.35, y + 0.33, head, ha="left", va="center",
                fontsize=9.5, fontweight="bold",
                color=VERMILION if is_open else INK, zorder=3)
        ax.text(x0 + box_w / 2, y - 0.28, body, ha="center", va="center",
                fontsize=8, color=GRAY if is_open else INK, zorder=3)
        ax.text(x0 + box_w - 0.25, y + 0.33, status, ha="right",
                va="center", fontsize=7.6, style="italic",
                color=VERMILION if is_open else GRAY, zorder=3)

    for y_top, y_bot in zip(ys[:-1], ys[1:]):
        ax.add_patch(FancyArrowPatch(
            (x0 + box_w / 2, y_top - box_h / 2 - 0.14),
            (x0 + box_w / 2, y_bot + box_h / 2 + 0.14),
            arrowstyle="-|>", mutation_scale=13, color=INK, lw=1.1,
            zorder=1))

    ax.text(0.0, 0.28, "Solid boxes: exact, gate-passing results.  "
            "Dashed box: identified open requirements — no atom is "
            "claimed.", fontsize=7.6, color=GRAY, va="bottom")
    audit_and_save(fig, path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bundle", type=Path, required=True)
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)

    summary, meson_flux, baryon_flux = load_bundle(args.bundle)

    fig_casimir(
        summary["meson"]["quadratic_casimir_spectrum"],
        {3.0: "octet — dim 8,  $C_2 = 3$"},
        0.45,
        "$|M\\rangle = \\frac{1}{\\sqrt{3}}(|r\\bar{r}\\rangle + "
        "|g\\bar{g}\\rangle + |b\\bar{b}\\rangle)$\n"
        "$\\langle T \\cdot \\bar{T} \\rangle = -4/3$  ·  "
        "generator residual $= 0$",
        "$3 \\otimes \\bar{3}$ decomposes exactly as $1 \\oplus 8$ "
        "with a unique singlet",
        args.out / "01_meson_casimir_decomposition.png", 4.4)

    fig_casimir(
        summary["baryon"]["quadratic_casimir_spectrum"],
        {3.0: "two octets — dim 16 ($8 \\oplus 8$),  $C_2 = 3$",
         6.0: "decuplet — dim 10,  $C_2 = 6$"},
        1.0,
        "$|B\\rangle = \\frac{1}{\\sqrt{6}}\\,\\epsilon_{abc}"
        "|abc\\rangle$\nevery pair $\\langle T_i \\cdot T_j \\rangle "
        "= -2/3$  ·  generator residual $= 0$",
        "$3 \\otimes 3 \\otimes 3$ decomposes exactly as "
        "$1 \\oplus 8 \\oplus 8 \\oplus 10$ with a unique singlet",
        args.out / "02_baryon_casimir_decomposition.png", 8.2)

    fig_gate_plane(summary, args.out / "03_z3_center_and_singlet_gate.png")
    fig_flux_networks(summary,
                      args.out / "04_native_compact_flux_networks.png")
    fig_charges(summary, args.out / "05_composite_charge_channels.png")
    fig_static_boundary(summary, meson_flux, baryon_flux,
                        args.out / "06_static_localization_boundary.png")
    fig_dependency_map(args.out / "07_composite_to_atomic_dependency_map.png")

    if AUDIT_FAILURES:
        print(f"\nTEXT AUDIT: FAIL ({len(AUDIT_FAILURES)} figures)")
        sys.exit(1)
    print("\nTEXT AUDIT: PASS — 7 figures, zero overlaps, zero clips")


if __name__ == "__main__":
    main()
