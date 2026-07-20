from pathlib import Path
import csv, hashlib, json, subprocess, tempfile
ROOT=Path(__file__).resolve().parents[1]
def sha(p):
 h=hashlib.sha256();h.update(p.read_bytes());return h.hexdigest()
v=json.loads((ROOT/'outputs/FINAL_VERIFICATION.json').read_text())
assert v['computed_verdict']=='PASS'
assert v['deep_run']['ticks']==1_000_000_000
assert v['deep_run']['B']+v['deep_run']['Q']+v['deep_run']['L']==1_000_000_000
assert v['deep_run']['threshold_ambiguities']==0
assert v['grammar']['interval_ambiguities']==0
assert v['slow_fast_crosscheck']['verdict']=='PASS'
manifest=json.loads((ROOT/'MANIFEST.json').read_text())
for row in manifest['files']:
 p=ROOT/row['path'];assert p.is_file();assert p.stat().st_size==row['bytes'];assert sha(p)==row['sha256']
print(json.dumps({'manifest_files':len(manifest['files']),'computed_verdict':'PASS'},indent=2))
