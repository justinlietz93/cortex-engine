#!/usr/bin/env python3
from __future__ import annotations

import hashlib
from pathlib import Path

root = Path(__file__).resolve().parents[1]
manifest = root / "MANIFEST_SHA256.txt"
if not manifest.exists():
    raise SystemExit("FAIL: MANIFEST_SHA256.txt missing")
for line in manifest.read_text(encoding="utf-8").splitlines():
    if not line.strip():
        continue
    expected, relative = line.split("  ", 1)
    path = root / relative
    if not path.is_file():
        raise SystemExit(f"FAIL: missing {relative}")
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    if digest != expected:
        raise SystemExit(f"FAIL: hash mismatch {relative}")
print("PASS: package manifest verified")
