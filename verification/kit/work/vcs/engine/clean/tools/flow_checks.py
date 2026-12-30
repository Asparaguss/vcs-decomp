"""Primary relocation controls for the finite US motion and display group."""
import re,struct,sys
from dataclasses import replace
from families import *
import relocation_flow as flow

def direct():
    flags=[0x3c100000,0x26110000,0x50850002,0x34100001,0x8e040000,0x03e00008,0]
    flow.prove(flags,0,16,{1,4},require)
    # A branch-likely instruction at word 2 skips the overwrite on the path
    # to the last consumer. A plain conditional always executes the slot.
    changes=[(2,0x10850002),(2,0x50850001),(2,0x00a00008),(2,0xffffffff),(2,0x10000002)]
    for site,x in changes:
        body=flags[:];body[site]=x
        try:flow.prove(body,0,16,{1,4},require)
        except Reject:pass
        else:raise AssertionError((site,x))
    return len(changes)

def run(tag):
    assert re.fullmatch(r'(?:stage[0-9]+-[0-9]+|build-[0-9]{4,})',tag)
    full=tag.startswith('build')
    folder=OUT/tag if full else OUT/'iteration'/tag
    if full:verified(int(tag[6:]))
    root=OUT/'source-snapshots'/tag/'src' if full else ROOT/'src'
    ref=Reference()
    results={}
    for row in read(folder/'functions.json'):
        pc=int(row['pc'],16)
        if pc not in flow.OWNERS:continue
        name=row['name']
        cfg=read(root/row['unit'].split('/')[0]/'unit.json')
        symbols={k:int(p,16) for k,p in {**cfg['functions'],**cfg['imports']}.items()}
        obj=(folder/row['object']).read_bytes()
        if full:assert sha(obj)==read(folder/'raw-hashes.json')[row['object']]
        fn=Elf(obj).functions()[name]
        assert sha(fn.body)==row['compiled_sha256']
        record=dict(pc=pc,bytes=row['stock'],linear=True,section='.text')
        result=compare(ref,record,fn,symbols)
        assert result['exact'] and row['exact']
        assert json.loads(json.dumps(result['targets']))==row['targets']
        negatives=[]
        def reject(label,test=fn,map_=symbols):
            check=compare(ref,record,test,map_)
            assert not check['exact'],(name,label)
            negatives.append([label,check['reason']])
        for i in range(0,len(fn.body),4):
            body=bytearray(fn.body);body[i+3]^=1
            reject('word-'+str(i),replace(fn,body=bytes(body)))
        for j,(i,k,s) in enumerate(fn.relocs):
            def edit(r):return replace(fn,relocs=fn.relocs[:j]+(r,)+fn.relocs[j+1:])
            reject('location-'+str(i),edit((i+4,k,s)))
            reject('kind-'+str(i),edit((i,k^1,s)))
            reject('target-'+str(i),map_={**symbols,s:symbols[s]+4})
            reject('omit-'+str(i),replace(fn,relocs=fn.relocs[:j]+fn.relocs[j+1:]))
            if s=='immediateShift':
                for bit in (4,8,1<<16,1<<21,1<<26):
                    b=bytearray(fn.body)
                    struct.pack_into('<I',b,i,word(b,i)^bit)
                    reject(f'component-{i}-{bit}',replace(fn,body=bytes(b)))
            if k in (5,6):
                reject('upper-'+str(i),map_={**symbols,s:symbols[s]+65536})
                reject('alias-'+str(i),edit((i,k,'decoy')),dict(symbols,decoy=symbols[s]))
                for bit in (1,1<<16,1<<21,1<<26):
                    b=bytearray(fn.body)
                    struct.pack_into('<I',b,i,word(b,i)^bit)
                    reject(f'operand-{i}-{bit}',replace(fn,body=bytes(b)))
        reject('order',replace(fn,relocs=fn.relocs[::-1]))
        extra=sorted(flow.repeated(pc,fn,symbols,require))
        results[hx(pc)]=dict(name=name,bytes=row['stock'],uses=extra,negative=negatives)
    assert len(results)==len(flow.OWNERS)
    r=dict(synthetic=direct(),script=filehash(Path(__file__)),decoder=filehash(Path(flow.__file__)),
           results=results,owners=len(results),rejected=sum(len(row['negative']) for row in results.values()),
           extra=sum(len(row['uses']) for row in results.values()))
    dest=OUT/'iteration'/('flow-primary-'+tag+'.json')
    if '--write' in sys.argv and not dest.exists():dump(dest,r)
    assert read(dest)==r
    print(tag,r['owners'],'owners',r['extra'],'reused lows',r['rejected'],'rejections')
if __name__=='__main__':run(sys.argv[1])
