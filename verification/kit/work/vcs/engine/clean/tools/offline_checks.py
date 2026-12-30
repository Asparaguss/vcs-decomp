"""Shared guards for offline lifted checks. A hook is never a covered function."""
from packed_checks import Guest,Program,bits,fp
from families import *
from stock_vm import fl
from itertools import product
import sys

def start(n):
    s={k:int(p,16) for k,p in read(OUT/f'build-{n:04d}/symbols.json').items()}
    targets=verified(n)
    engine=Program()
    m=Guest(engine,0x08ba0000,0x200000)
    m.r[28]=BASE+Reference().gp
    return m,engine,s,targets

def coverage(m,s,targets,names,hooks=(),originals=()):
    used=set()
    covered=set()
    for pc,entry in registry().items():
        for span in entry['ranges'].split():
            start,end=(int(x,16) for x in span.split('-'))
            ins={v for v in m.visited if start<=v<end}
            if ins:used.add(pc);covered.update(ins)
    assert covered==m.visited,sorted(m.visited-covered)
    assert used-targets.keys()<=set(originals),sorted(hx(p) for p in used-targets.keys())
    assert m.external=={s[k] for k in hooks} and not used&m.external,m.external
    assert {s[k] for k in names}<=used&targets.keys(),[k for k in names if s[k] not in used&targets.keys()]
    return dict(matched={hx(p):targets[p]['stock_sha256'] for p in sorted(used) if p in targets},
                stock_only=sorted(hx(p) for p in used-targets.keys()),hooks=list(hooks))

def run(label,fn):
    n=int(sys.argv[1])
    data=fn(n)
    path=ROOT_FAMILY/f'{label}-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['matched']),'whole matches',data['stock_only'],'stock only',data.get('tests',{}))
