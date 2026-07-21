#!/usr/bin/env python3
from pathlib import Path
import nbformat
from nbclient import NotebookClient

package=Path(__file__).resolve().parents[1]
path=package/'notebooks'/'native_baryon_transport_hydrogen.ipynb'
nb=nbformat.read(path,as_version=4)
client=NotebookClient(nb,timeout=300,kernel_name='python3')
client.execute()
for index, cell in enumerate(nb.cells):
    cell['id'] = f'claim-cell-{index:02d}'
    cell.metadata.pop('execution', None)
nbformat.write(nb,path)
print('PASS: executed notebook')
