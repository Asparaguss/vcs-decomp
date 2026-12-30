"""Lighting component GP controls. Test byte image and each relocated operand separately."""
import re,sys
from dataclasses import replace
from families import *
import light_fields as proof

def controls(tag):
    assert re.fullmatch(r'(?:stage[0-9]+-[0-9]+|build-[0-9]{4,})',tag)
    full=tag.startswith('build')
    folder=OUT/tag if full else OUT/'iteration'/tag
    if full:verified(int(tag[6:]))
    root=OUT/'source-snapshots'/tag/'src' if full else ROOT/'src'
    ref=Reference()
    results={}
    for row in read(folder/'functions.json'):
        pc=int(row['pc'],16)
        if pc not in proof.OWNERS:continue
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
        negatives=Counter()
        def reject(label,test=fn,map_=symbols):
            check=compare(ref,record,test,map_)
            assert not check['exact'],(name,label)
            negatives[label]+=1
        for bit in range(8*len(fn.body)):
            body=bytearray(fn.body);body[bit>>3]^=1<<(bit&7)
            reject('bit',replace(fn,body=bytes(body)))
        for j,(i,k,s) in enumerate(fn.relocs):
            def edit(r):return replace(fn,relocs=fn.relocs[:j]+(r,)+fn.relocs[j+1:])
            reject('site',edit((i+4,k,s)))
            reject('kind',edit((i,k^1,s)))
            reject('missing',replace(fn,relocs=fn.relocs[:j]+fn.relocs[j+1:]))
            reject('duplicate',replace(fn,relocs=fn.relocs+(fn.relocs[j],)))
            for delta in (-4,1,4,65536):
                reject('target',map_={**symbols,s:symbols[s]+delta})
            if k==7:reject('alias',edit((i,k,'decoy')),dict(symbols,decoy=symbols[s]))
        reject('order',replace(fn,relocs=fn.relocs[::-1]))
        banks={i:0 for i,t,n in fn.relocs if t==7 and n in proof.ADDRESSES}
        for i in banks:
            for delta in (-4,4):
                body=bytearray(fn.body)
                old=int.from_bytes(body[i:i+2],'little')
                body[i:i+2]=((old+delta)&65535).to_bytes(2,'little')
                reject('lane',replace(fn,body=bytes(body)))
        results[hx(pc)]=dict(name=name,bytes=row['stock'],component_offsets=sorted(banks),
                              compiled=row['compiled_sha256'],rejected=dict(negatives))
    assert len(results)==len(proof.OWNERS)
    r=dict(script=filehash(Path(__file__)),decoder=filehash(Path(proof.__file__)),results=results,
           total=sum(sum(row['rejected'].values()) for row in results.values()))
    dest=OUT/'iteration'/('light-primary-'+tag+'.json')
    if '--write' in sys.argv and not dest.exists():dump(dest,r)
    assert read(dest)==r
    print(tag,len(results),'owners',r['total'],'rejections')
if __name__=='__main__':controls(sys.argv[1])
