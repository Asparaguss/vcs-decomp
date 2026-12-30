"""Bundle the pinned runtime's read-only files for one WSL filesystem read."""
from pathlib import Path
import hashlib,sys,zipfile

def pack(runtime):
    assets=runtime/'assets'
    files=sorted(p for p in assets.rglob('*') if p.is_file())
    if not files:raise ValueError('Missing PPSSPP assets')
    bundle=runtime/'assets.zip'
    with zipfile.ZipFile(bundle,'x') as out:
        for path in files:
            meta=zipfile.ZipInfo(path.relative_to(assets).as_posix())
            meta.create_system=3
            out.writestr(meta,path.read_bytes(),compress_type=zipfile.ZIP_DEFLATED,compresslevel=1)
    print(len(files),bundle.stat().st_size,hashlib.sha256(bundle.read_bytes()).hexdigest())

if __name__=='__main__':pack(Path(sys.argv[1]))
