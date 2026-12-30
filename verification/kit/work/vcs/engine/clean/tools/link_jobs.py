"""Schedule the independent load addresses and objdiff, preserving all validation.
Child processes receive only compiler output and symbols through private pipes.
"""
from linkage import link,objdiff_exact
from objects import BASE,OUT,Reference,Function
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json,sys,subprocess

def encode(accepted,symbols,tables):
    rows=[[pc,f.name,f.body.hex(),f.relocs,f.section,f.offset] for pc,f in sorted(accepted.items())]
    return json.dumps([rows,symbols,tables],separators=(',',':')).encode('ascii')

def decode(raw):
    rows,symbols,tables=json.loads(raw)
    accepted={pc:Function(n,bytes.fromhex(code),tuple(map(tuple,relocs)),sec,off)
              for pc,n,code,relocs,sec,off in rows}
    assert len(accepted)==len(rows)
    return accepted,symbols,tables

def subprocess_link(base,dest,payload):
    cmd=[sys.executable,'-B',Path(__file__).resolve(),str(base),dest]
    result=subprocess.run(cmd,input=payload,capture_output=True,timeout=120,
                          creationflags=subprocess.CREATE_NO_WINDOW)
    if result.returncode:raise RuntimeError('link',base,result.returncode,result.stderr[-2048:])
    return json.loads(result.stdout)

def complete(ref,accepted,symbols,dest,tables,mode):
    bases=(BASE,BASE+0x8000)
    def single(b):return link(ref,accepted,symbols,dest/f'link-{b:08x}',b,tables)
    def diagnostic():return objdiff_exact(ref,accepted,symbols,dest/'objdiff')
    if mode=='serial':return [single(b) for b in bases],diagnostic()
    assert mode in ('threads','processes')
    with ThreadPoolExecutor(max_workers=2) as pool:
        if mode=='processes':
            payload=encode(accepted,symbols,tables)
            assert decode(payload)==(accepted,symbols,tables)
            pending=[pool.submit(subprocess_link,b,dest,payload) for b in bases]
        else:
            pending=[pool.submit(single,b) for b in bases]
        result=diagnostic()
        return [p.result() for p in pending],result

if __name__=='__main__':
    branch=int(sys.argv[1]);root=Path(sys.argv[2]).resolve()
    assert branch in (BASE,BASE+0x8000) and root.is_relative_to(OUT) and root.is_dir()
    fs,syms,tbl=decode(sys.stdin.buffer.read())
    print(json.dumps(link(Reference(),fs,syms,root/f'link-{branch:08x}',branch,tbl)))
