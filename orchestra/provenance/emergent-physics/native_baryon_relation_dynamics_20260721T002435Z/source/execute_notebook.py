#!/usr/bin/env python3
from pathlib import Path
import nbformat
from nbclient import NotebookClient

root=Path(__file__).resolve().parents[1]
path=root/'notebooks'/'native_baryon_relation_dynamics.ipynb'
nb=nbformat.read(path,as_version=4)
client=NotebookClient(nb,timeout=120,kernel_name='python3',allow_errors=False)
client.execute()
for cell in nb.cells:
    cell.metadata.pop('execution',None)
nb.metadata.pop('widgets',None)
nbformat.write(nb,path)
code=[c for c in nb.cells if c.cell_type=='code']
for cell in code:
    outputs=cell.get('outputs',[])
    has_image=any('image/png' in o.get('data',{}) for o in outputs if o.output_type in ('display_data','execute_result'))
    text='\n'.join(o.get('text','') for o in outputs if o.output_type=='stream')
    if not has_image or 'PASS' not in text:
        raise AssertionError('every claim cell must emit a figure and PASS')
print(f'PASS executed {len(code)} claim cells')
