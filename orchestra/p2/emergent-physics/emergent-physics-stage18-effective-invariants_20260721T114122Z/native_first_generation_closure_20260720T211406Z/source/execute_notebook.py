#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path
import nbformat
from nbconvert.preprocessors import ExecutePreprocessor

root = Path(__file__).resolve().parents[1]
path = root / "notebooks" / "first_generation_closure.ipynb"
nb = nbformat.read(path, as_version=4)
executor = ExecutePreprocessor(timeout=180, kernel_name="python3")
executor.preprocess(nb, {"metadata": {"path": str(root)}})
nbformat.write(nb, path)
for index, cell in enumerate(nb.cells):
    if cell.cell_type == "code":
        text = "\n".join(output.get("text", "") for output in cell.get("outputs", []) if output.output_type == "stream")
        if "PASS" not in text:
            raise AssertionError(f"cell {index} did not print PASS")
print("Notebook execution PASS")
