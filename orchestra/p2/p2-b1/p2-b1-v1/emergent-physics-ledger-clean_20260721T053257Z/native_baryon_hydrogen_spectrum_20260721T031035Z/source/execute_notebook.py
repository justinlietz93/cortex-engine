#!/usr/bin/env python3
from pathlib import Path
import json
import nbformat
from nbclient import NotebookClient

ROOT = Path(__file__).resolve().parents[1]
source = ROOT / 'notebooks' / 'native_baryon_hydrogen_observatory.ipynb'
executed = ROOT / 'notebooks' / 'native_baryon_hydrogen_observatory.executed.ipynb'
nb = nbformat.read(source, as_version=4)
client = NotebookClient(nb, timeout=300, kernel_name='python3', allow_errors=False, record_timing=False, shutdown_kernel='immediate')
client.execute()
nbformat.write(nb, executed)
checks = []
for index, cell in enumerate(nb.cells):
    if cell.cell_type != 'code':
        continue
    text = ''
    images = 0
    for output in cell.get('outputs', []):
        if output.output_type == 'stream':
            text += output.get('text', '')
        if output.output_type in ('display_data','execute_result') and 'image/png' in output.get('data', {}):
            images += 1
    checks.append({'cell_index': index, 'has_pass': 'PASS' in text, 'image_outputs': images, 'text': text.strip()})
status = {'code_cells': len(checks), 'all_have_pass': all(x['has_pass'] for x in checks), 'all_have_figure': all(x['image_outputs'] >= 1 for x in checks), 'cells': checks}
(ROOT/'validation'/'notebook_execution.json').write_text(json.dumps(status, indent=2)+'\n')
if not status['all_have_pass'] or not status['all_have_figure']:
    raise SystemExit(1)
import os
import psutil
for child in psutil.Process(os.getpid()).children(recursive=True):
    try:
        child.terminate()
    except psutil.Error:
        pass
_, alive = psutil.wait_procs(psutil.Process(os.getpid()).children(recursive=True), timeout=2)
for child in alive:
    try:
        child.kill()
    except psutil.Error:
        pass
print(json.dumps({'executed_notebook': str(executed), **{k:v for k,v in status.items() if k!='cells'}}))
import sys
sys.stdout.flush()
os._exit(0)
