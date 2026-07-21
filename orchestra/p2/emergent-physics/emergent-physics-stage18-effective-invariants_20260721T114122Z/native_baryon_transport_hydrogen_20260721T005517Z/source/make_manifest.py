#!/usr/bin/env python3
from __future__ import annotations
import hashlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "MANIFEST_SHA256.txt"
EXCLUDED = {"MANIFEST_SHA256.txt"}

def digest(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            h.update(block)
    return h.hexdigest()

rows=[]
for path in sorted(ROOT.rglob("*")):
    if not path.is_file():
        continue
    rel=path.relative_to(ROOT).as_posix()
    if rel in EXCLUDED or "__pycache__" in path.parts or rel.endswith(".pyc"):
        continue
    rows.append(f"{digest(path)}  {rel}")
OUT.write_text("\n".join(rows)+"\n",encoding="utf-8")
print(f"wrote {len(rows)} entries to {OUT}")
