#!/usr/bin/env python3
from __future__ import annotations
import hashlib
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
manifest=ROOT/'MANIFEST_SHA256.txt'
errors=[]
count=0
for line in manifest.read_text(encoding='utf-8').splitlines():
    if not line.strip(): continue
    expected, rel=line.split('  ',1)
    path=ROOT/rel
    if not path.is_file():
        errors.append(f'MISSING {rel}'); continue
    h=hashlib.sha256(path.read_bytes()).hexdigest()
    if h!=expected: errors.append(f'MISMATCH {rel}: {h} != {expected}')
    count+=1
if errors:
    print('\n'.join(errors))
    raise SystemExit(1)
print(f'PASS: {count} manifest entries verified')
