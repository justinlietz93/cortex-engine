#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import json
import subprocess
import sys
import tempfile
from pathlib import Path


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def main() -> int:
    root = Path(__file__).resolve().parent
    subprocess.run([sys.executable, str(root / "source/native_area_biform_probe.py")], check=True, stdout=subprocess.DEVNULL)
    summary = json.loads((root / "results/summary.json").read_text(encoding="utf-8"))
    assert summary["all_gates_pass"] is True

    oi7 = json.loads((root / "evidence/OI7_5_FIRST_L_SUMMARY.json").read_text(encoding="utf-8"))
    assert summary["CF09_field_strength_exact"] == oi7["qgt_candidate"]["omega_cphi_exact"]
    assert summary["first_L"]["nonzero_area_cells"] == oi7["first_l_geometry"]["nonzero_triangle_count"]

    manifest = root / "MANIFEST_SHA256.txt"
    if manifest.exists():
        for line in manifest.read_text(encoding="utf-8").splitlines():
            digest, rel = line.split("  ", 1)
            assert sha256(root / rel) == digest, rel

    print("area-bi-form package validation: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
