#!/usr/bin/env python3
from pathlib import Path
import nbformat
from nbclient import NotebookClient

ROOT = Path(__file__).resolve().parents[1]
source = ROOT / "notebooks/deep_wide_matter_sweep.ipynb"
executed = ROOT / "notebooks/deep_wide_matter_sweep.executed.ipynb"
notebook = nbformat.read(source, as_version=4)
result = NotebookClient(notebook, timeout=180, kernel_name="python3").execute()
nbformat.write(result, executed)
