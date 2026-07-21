#!/usr/bin/env python3
from __future__ import annotations
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOLERATED = {'.pytest_cache', '__pycache__'}


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()

summary = json.loads((ROOT/'results'/'summary.json').read_text())
gates = json.loads((ROOT/'results'/'gate_matrix.json').read_text())
audit = json.loads((ROOT/'results'/'independent_symbolic_audit.json').read_text())
notebook = json.loads((ROOT/'validation'/'notebook_execution.json').read_text())
required = [
    'README.md', 'NATIVE_BARYON_HYDROGEN_SPECTRUM_REPORT.md', 'PACKAGE_SUMMARY.json', 'REPRODUCE.sh',
    'source/native_baryon_hydrogen.py', 'source/symbolic_audit.py', 'source/build_notebook.py',
    'source/execute_notebook.py', 'source/check_executed_notebook.py', 'source/validate_package.py',
    'notebooks/native_baryon_hydrogen_observatory.ipynb',
    'notebooks/native_baryon_hydrogen_observatory.executed.ipynb',
    'formal/BaryonHydrogen.lean', 'formal/README.md',
    'results/summary.json', 'results/gate_matrix.json', 'results/independent_symbolic_audit.json',
]
missing = [p for p in required if not (ROOT/p).is_file()]
figures = sorted((ROOT/'figures').glob('*.png'))
small_figures = [f.name for f in figures if f.stat().st_size < 20_000]
checks = {
    'all_research_gates_pass': bool(summary['all_gates_pass']) and all(g['status']=='PASS' for g in gates),
    'independent_symbolic_audit_pass': bool(audit['all_exact_checks_pass']),
    'notebook_all_cells_pass': bool(notebook['all_have_pass']),
    'notebook_all_cells_have_figure': bool(notebook['all_have_figure']),
    'nine_individual_figures_present': len(figures) == 9,
    'all_figures_nontrivial': not small_figures,
    'required_files_present': not missing,
    'engine_mutation_declared_false': json.loads((ROOT/'PACKAGE_SUMMARY.json').read_text())['engine_mutation'] is False,
    'upstream_snapshot_count_11': len(list((ROOT/'upstream_snapshots').glob('*.json'))) == 11,
}
status = 'PASS' if all(checks.values()) else 'FAIL'
payload = {
    'status': status,
    'checks': checks,
    'missing_files': missing,
    'small_figures': small_figures,
    'figure_count': len(figures),
    'research_gate_count': len(gates),
    'notebook_code_cells': notebook['code_cells'],
    'lean_status': 'THEOREM_SURFACE_SUPPLIED_NOT_LOCALLY_COMPILED',
}
(ROOT/'validation'/'package_validation.json').write_text(json.dumps(payload, indent=2, sort_keys=True)+'\n')

files = []
for path in sorted(ROOT.rglob('*')):
    if not path.is_file():
        continue
    if any(part in TOLERATED for part in path.parts):
        continue
    rel = path.relative_to(ROOT).as_posix()
    if rel in {'MANIFEST_SHA256.txt', 'validation/reproduction_run.txt'}:
        continue
    files.append((sha256(path), rel))
(ROOT/'MANIFEST_SHA256.txt').write_text(''.join(f'{digest}  {rel}\n' for digest,rel in files))
print(json.dumps({'status': status, 'manifest_entries': len(files), 'figure_count': len(figures), 'notebook_cells': notebook['code_cells']}))
raise SystemExit(0 if status == 'PASS' else 1)
