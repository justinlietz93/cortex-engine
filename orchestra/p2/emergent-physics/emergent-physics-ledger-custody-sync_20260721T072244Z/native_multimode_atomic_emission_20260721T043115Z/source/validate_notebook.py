#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path
import nbformat

root = Path(__file__).resolve().parents[1]
path = root / "notebooks" / "native_multimode_atomic_emission.executed.ipynb"
nb = nbformat.read(path, as_version=4)
code_cells = [cell for cell in nb.cells if cell.cell_type == "code"]
for index, cell in enumerate(code_cells, start=1):
    source = cell.source
    forbidden = ("open(", "Path(", ".read_", ".write_", "np.load", "to_csv", "read_csv")
    if any(token in source for token in forbidden):
        raise SystemExit(f"FAIL: filesystem I/O token in claim cell {index}")
    outputs = cell.get("outputs", [])
    has_figure = any(output.output_type == "display_data" and "image/png" in output.get("data", {}) for output in outputs)
    text = "\n".join(output.get("text", "") for output in outputs if output.output_type == "stream")
    if not has_figure or "PASS" not in text or not any(char.isdigit() for char in text):
        raise SystemExit(f"FAIL: claim cell {index} lacks figure, numeric output, or PASS")
print(f"PASS: {len(code_cells)}/{len(code_cells)} code cells each contain a figure, numeric output, and PASS; no filesystem I/O in claim cells.")
