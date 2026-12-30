"""Independent fresh reads of stable artifacts and raw compiler objects.
The four declared debug timestamp bytes are the sole permitted difference.
"""
from objects import Elf,canonical_debug_copy,word,sha,filehash
from cpu_budget import Budget
from contextlib import nullcontext
from concurrent.futures import ThreadPoolExecutor
import json

IGNORED=('reproduction.json','independent.json','controls.json','dashboard.html')
def files(folder):
    return {p.relative_to(folder).as_posix():p for p in folder.rglob('*') if p.is_file()
            and p.relative_to(folder).parts[0] not in ('objects','raw-hashes.json')
            and p.name not in IGNORED}

def check_raw(a,b,h1,h2):
    assert sha(a)==h1 and sha(b)==h2,'compiler object changed'
    assert canonical_debug_copy(a)==canonical_debug_copy(b),'object drift'
    if a!=b:
        loc=Elf(a).names['.debug_srcinfo'].offset+16
        assert a[:loc]==b[:loc] and a[loc+4:]==b[loc+4:]
        return dict(offset=loc,old=word(a,loc),new=word(b,loc))

def compare_outputs(other,dest,original_objects,jobs=1):
    assert 1<=jobs<=12 and other!=dest
    a,b=files(other),files(dest)
    previous=json.loads((other/'raw-hashes.json').read_bytes())
    assert previous.keys()==original_objects.keys()
    for inputs,root in ((previous,other),(original_objects,dest)):
        assert all(k.startswith('objects/') and '..' not in k and '\\' not in k for k in inputs)
        assert set(inputs)=={x.relative_to(root).as_posix() for x in (root/'objects').rglob('*') if x.is_file()}
    different=[];changes={}
    limiter=Budget(jobs,interval=.1) if jobs>1 else None
    def verify(task):
        kind,key=task
        with limiter.slot() if limiter else nullcontext():
            if kind=='stable':
                return key not in a or key not in b or filehash(a[key])!=filehash(b[key])
            return check_raw((other/key).read_bytes(),(dest/key).read_bytes(),previous[key],original_objects[key])
    todo=[('stable',k) for k in sorted(a.keys()|b.keys())]+[('raw',k) for k in sorted(previous)]
    with limiter or nullcontext(),ThreadPoolExecutor(max_workers=jobs) as pool:
        for (kind,key),value in zip(todo,pool.map(verify,todo),strict=True):
            if kind=='stable':
                if value:different.append(key)
            elif value:changes[key]=value
    return (len(a),different,changes,limiter.summary() if limiter else None)
