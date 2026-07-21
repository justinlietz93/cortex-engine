#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path

import nbformat
from nbclient import NotebookClient


def main() -> int:
    package = Path(__file__).resolve().parents[1]
    path = package / "notebooks" / "native_color_singlet_composites.ipynb"
    notebook = nbformat.read(path, as_version=4)
    client = NotebookClient(notebook, timeout=180, kernel_name="python3", allow_errors=False)
    client.execute()
    for cell in notebook.cells:
        cell.metadata.pop("execution", None)
    notebook.metadata.pop("widgets", None)
    nbformat.write(notebook, path)
    code_cells = [cell for cell in notebook.cells if cell.cell_type == "code"]
    for cell in code_cells:
        outputs = cell.get("outputs", [])
        has_image = any("image/png" in output.get("data", {}) for output in outputs if output.output_type in ("display_data", "execute_result"))
        text = "\n".join(output.get("text", "") for output in outputs if output.output_type == "stream")
        if not has_image or "PASS" not in text:
            raise AssertionError("every claim cell must emit a figure and PASS")
    print(f"PASS executed {len(code_cells)} claim cells")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
