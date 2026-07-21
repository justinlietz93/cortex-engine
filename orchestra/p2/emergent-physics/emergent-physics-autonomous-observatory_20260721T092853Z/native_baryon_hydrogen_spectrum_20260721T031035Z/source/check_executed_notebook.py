#!/usr/bin/env python3
from pathlib import Path
import json
import nbformat
ROOT=Path(__file__).resolve().parents[1]
path=ROOT/'notebooks'/'native_baryon_hydrogen_observatory.executed.ipynb'
nb=nbformat.read(path,as_version=4)
checks=[]
for index,cell in enumerate(nb.cells):
    if cell.cell_type!='code': continue
    text=''; images=0
    for out in cell.get('outputs',[]):
        if out.output_type=='stream': text += out.get('text','')
        if out.output_type in ('display_data','execute_result') and 'image/png' in out.get('data',{}): images += 1
    checks.append({'cell_index':index,'has_pass':'PASS' in text,'image_outputs':images,'text':text.strip()})
status={'code_cells':len(checks),'all_have_pass':all(x['has_pass'] for x in checks),'all_have_figure':all(x['image_outputs']>=1 for x in checks),'cells':checks}
(ROOT/'validation'/'notebook_execution.json').write_text(json.dumps(status,indent=2)+'\n')
if not(status['code_cells']==8 and status['all_have_pass'] and status['all_have_figure']): raise SystemExit(1)
print(json.dumps({'executed_notebook_validation':'PASS','code_cells':8,'all_have_figures':True}))
