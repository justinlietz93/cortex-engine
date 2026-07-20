from pathlib import Path
import zipfile,sys
root=Path(sys.argv[1]).resolve();out=Path(sys.argv[2]).resolve()
with zipfile.ZipFile(out,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=9) as z:
 for p in sorted(x for x in root.rglob('*') if x.is_file()):
  rel=(Path(root.name)/p.relative_to(root)).as_posix();info=zipfile.ZipInfo(rel,(1980,1,1,0,0,0));info.compress_type=zipfile.ZIP_DEFLATED;info.external_attr=0o100644<<16
  z.writestr(info,p.read_bytes(),compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
