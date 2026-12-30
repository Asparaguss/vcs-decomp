"""Recheck multi-switch objects, including exchanges across table boundaries."""
from families import *
from jump_tables import extract
import sys
def verify(n):
    p=OUT/f'build-{n:04d}'
    ref=Reference()
    t=read(p/'tables.json')
    f=read(p/'objects.json')
    s={k:int(v,16) for k,v in read(p/'symbols.json').items()}
    report={}
    for unit in sorted({v['unit'] for v in t.values()}):
        data=(p/f[unit]['object']).read_bytes()
        elf=Elf(data)
        tables={name:r for name,r in t.items() if r['unit']==unit}
        rows=extract(ref,elf,unit,s,tables)[1]
        assert rows==tables
        rel=elf.names['.rel.rodata']
        nrel=rel.size//8
        repeat=[]
        labels={x['local_offset']+i:name for name,x in rows.items() for i in range(0,x['bytes'],4)}
        for j in range(1,nrel):
            a=rel.offset+8*j
            if labels[word(data,a)]==labels[word(data,a-8)]:continue
            bad=data[:a-8]+data[a:a+8]+data[a-8:a]+data[a+8:]
            try:extract(ref,Elf(bad),unit,s,tables)
            except Reject as err:
                assert str(err)=='translation unit switch relocation order'
                repeat.append(j)
            else:raise AssertionError((unit,j))
        assert len(repeat)==len(rows)-1
        report[unit]=dict(sha256=sha(data),rejected_orders=repeat,tables=len(rows),sites=nrel)
    return dict(checked=n,units=report,total=len(t),swaps=sum(len(v['rejected_orders']) for v in report.values()),
                sites=sum(v['sites'] for v in report.values()))
if __name__=='__main__':
    n=int(sys.argv[1])
    record=verify(n)
    path=ROOT_FAMILY/f'table-order-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,record)
    assert record==read(path)
    print(record['total'],'tables',record['sites'],'sites',record['swaps'],'inter-table exchanges rejected')
