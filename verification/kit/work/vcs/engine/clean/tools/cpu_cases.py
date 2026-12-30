"""Shared guards for authored standalone CPU cases, including all non-stack stores."""
from offline_checks import *
from frame_index_checks import Case,AREA

def check_cases(n,rows,expected,files,scope):
    m,engine,s,targets=start(n)
    observed=[];store=m.store;sp=m.r[29];gp=m.r[28]
    def checked(p,x,n=4):
        if not (sp-8192<=p<sp+128):
            observed.append((p,x&((1<<(8*n))-1),n))
        store(p,x,n)
    m.store=checked
    tests=Counter();calls=Counter();details=[]
    for f in rows:
        observed.clear()
        m.put(f.address,f.before)
        result=m.run(s[f.name],*f.args)
        where=(f.name,f.group,f.args)
        assert m.r[29]==sp and m.r[28]==gp,where
        assert f.result is None or result==f.result,(where,hex(result),hex(f.result))
        assert tuple(observed)==f.writes,(where,observed,f.writes)
        assert m.get(f.address,len(f.before))==f.after,where
        tests[f.group]+=1;calls[f.name]+=1
        details.append((f.name,f.address,f.args,sha(f.before),sha(f.after),f.writes,f.result))
    cov=coverage(m,s,targets,expected)
    assert len(cov['matched'])==len(expected)
    return dict(**cov,tests=dict(tests),calls=dict(calls),cases=digest(details),
                sources={p.name:filehash(p) for p in (Path(__file__),*files)},scope=scope)
