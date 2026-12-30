"""Recheck immutable messages and tracks or a new candidate. No primary imports."""
from snc_check_v2 import Source, Labels, HERE, load, number, require, save, sha, BASE, Invalid
from dataclasses import replace
from pathlib import Path
import queue_flow as proof
import struct,sys,re

def vectors():
    # Synthetic alternate paths. A likely branch executes its delay only on
    # the taken edge. In the first example that edge jumps beyond the load.
    hi=0x3c100000
    overwrite=0x34100001
    load=0x8e040000
    end=[0x03e00008,0]
    checks=[
        ('likely_skip',[hi,0x50850002,overwrite,load]+end,0,3,16,True),
        ('normal_clobber',[hi,0x10850002,overwrite,load]+end,0,3,16,False),
        ('bypass_upper',[0x10850002,0,hi,load]+end,2,3,16,False),
        ('saved_across_call',[hi,0x0c000000,0,load]+end,0,3,16,True),
        ('volatile_across_call',[0x3c070000,0x0c000000,0,0x8ce40000]+end,0,3,7,False),
        ('load_in_delay',[hi,0x50850002,load,overwrite]+end,0,2,16,True),
        ('dead_producer',[0x10000002,0,hi,load]+end,2,3,16,False),
        ('ragged_loop',[hi,load,overwrite,0x1485fffd,0]+end,0,1,16,False),
        ('indirect',[hi,0x00a00008,0,load]+end,0,3,16,False),
        ('unknown',[hi,0xffffffff,load]+end,0,2,16,False)]
    for label,seq,hi,lo,r,wanted in checks:
        try:proof.reaches(proof.graph(seq),hi,lo,r)
        except Invalid:actual=False
        else:actual=True
        require(actual==wanted,'flow test '+label)
    return {c[0]:c[-1] for c in checks}

def run(tag):
    require(re.fullmatch(r'(?:stage[0-9]+-[0-9]+|build-[0-9]{4,})',tag),'test name')
    full=tag.startswith('build')
    base=HERE.parent/tag if full else HERE.parent/'iteration'/tag
    source=HERE.parent/'source-snapshots'/tag/'src' if full else HERE.parents[3]/'work/vcs/engine/clean/src'
    data=Source()
    rows=load(base/'functions.json')
    found={}
    try:
        cases=vectors()
        for row in rows:
            addr=number(row['pc'])
            if addr not in proof.OWNERS:continue
            key=proof.OWNERS[addr]
            obj=Labels(base/row['object'])
            path=Path(row['unit']).parent/'unit.json'
            if full:
                meta=load(HERE/('v2-'+tag+'.json'))
                for name in ('functions','inputs','raw-hashes'):
                    require(meta['pins'][name]==sha((base/(name+'.json')).read_bytes()),'changed '+name)
                require(load(base/'raw-hashes.json')[row['object']]==obj.sha,'unit hash')
                require(load(base/'inputs.json')['sources']['src/'+path.as_posix()]==sha((source/path).read_bytes()),'symbols')
            cfg=load(source/path)
            symbols={**cfg['functions'],**cfg['imports']}
            fn=obj.functions[key]
            stats=data.evaluate(addr,fn,symbols)
            require(row['name']==key and stats['exact'] and row['exact'] and
                    stats['targets']==row['targets'] and stats['stock_sha256']==row['bound_sha256'],'owner '+key)
            linked={str(v):sha(data.assemble(addr,fn,symbols,v)[0]) for v in (BASE,BASE+0x8000)}
            fails=[]
            def reject(label,x=fn,s=symbols):
                try:data.assemble(addr,x,s)
                except Invalid:fails.append(label)
                else:raise AssertionError((key,label))
            for i in range(0,len(fn.data),4):
                z=bytearray(fn.data)
                z[i]^=1
                reject(f'word-{i}',replace(fn,data=bytes(z)))
            for j,(i,t,s) in enumerate(fn.refs):
                def edit(r):return replace(fn,refs=fn.refs[:j]+(r,)+fn.refs[j+1:])
                reject(f'type-{i}',edit((i,t^1,s)))
                reject(f'site-{i}',edit((i+4,t,s)))
                reject(f'drop-{i}',replace(fn,refs=fn.refs[:j]+fn.refs[j+1:]))
                reject(f'duplicate-{i}',replace(fn,refs=fn.refs+(fn.refs[j],)))
                reject(f'symbol-{i}',s={**symbols,s:number(symbols[s])+4})
                if s=='immediateShift':
                    for lane in (0,4,8,12,65532):
                        if lane==int.from_bytes(fn.data[i:i+2],'little'):continue
                        z=bytearray(fn.data)
                        struct.pack_into('<H',z,i,lane)
                        reject(f'component-{i}-{lane}',replace(fn,data=bytes(z)))
                if t in (5,6):
                    reject(f'other-segment-{i}',s={**symbols,s:BASE+0x1000})
                    reject(f'high-{i}',s={**symbols,s:number(symbols[s])+0x10000})
                    reject(f'alias-{i}',edit((i,t,'wrong')),dict(symbols,wrong=symbols[s]))
                    for k in (0x20,1):
                        z=bytearray(fn.data)
                        z[i+2]^=k
                        reject(f'operand-{i}-{k}',replace(fn,data=bytes(z)))
            reject('order',replace(fn,refs=fn.refs[::-1]))
            found[key]=dict(pc=row['pc'],words=len(fn.data)//4,targets=stats['targets'],
                            loaded=linked,rejected=fails,raw=sha(fn.data))
    finally:data.images.clear()
    require(len(found)==len(proof.OWNERS),'not all high owners were checked')
    doc=dict(script=sha(Path(__file__).read_bytes()),decoder=sha(Path(proof.__file__).read_bytes()),
             controls=cases,owners=found,tag=tag,rejections=sum(len(r['rejected']) for r in found.values()))
    save(HERE/('flow-controls-'+tag+'.json'),doc,'--write' in sys.argv)
    print(tag,len(found),'complete functions',len(cases),'synthetic graphs',doc['rejections'],'corruptions rejected')
if __name__=='__main__':run(sys.argv[1])
