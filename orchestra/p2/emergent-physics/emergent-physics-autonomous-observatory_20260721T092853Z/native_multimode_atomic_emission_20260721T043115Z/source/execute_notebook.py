#!/usr/bin/env python3
from __future__ import annotations

import json
from pathlib import Path

import nbformat
from nbclient import NotebookClient

ROOT = Path(__file__).resolve().parents[1]
source = ROOT / "notebooks" / "native_multimode_atomic_emission.ipynb"
out = ROOT / "notebooks" / "native_multimode_atomic_emission.executed.ipynb"
nb = nbformat.read(source, as_version=4)
client = NotebookClient(nb, timeout=300, kernel_name="python3", resources={"metadata": {"path": str(ROOT)}})
client.execute()

# Keep the executed artifact deterministic by retaining results while removing runtime timestamps.
for cell in nb.cells:
    cell.metadata.pop("execution", None)
nb.metadata.pop("widgets", None)
nbformat.write(nbformat.from_dict(json.loads(json.dumps(nb))), out)
print(out)
