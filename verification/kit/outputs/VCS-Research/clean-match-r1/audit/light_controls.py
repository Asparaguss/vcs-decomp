"""Independent corruption controls. No primary reader, proof or input from its output."""
from snc_check_v2 import Source, Labels, HERE, load, number, require, save, sha, BASE, Invalid
from dataclasses import replace
from pathlib import Path
import lighting,sys,re

def run(tag):
    require(re.fullmatch(r'(?:stage[0-9]+-[0-9]+|build-[0-9]{4,})',tag),'test name')
    full=tag.startswith('build')
    base=HERE.parent/tag if full else HERE.parent/'iteration'/tag
    source=HERE.parent/'source-snapshots'/tag/'src' if full else HERE.parents[3]/'work/vcs/engine/clean/src'
    data=Source()
    rows=load(base/'functions.json')
    found={}
    try:
        for row in rows:
            addr=number(row['pc'])
            if addr not in lighting.ENTRIES:continue
            key=lighting.ENTRIES[addr]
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
            for i in range(len(fn.data)):
                for bit in range(8):
                    z=bytearray(fn.data)
                    z[i]^=1<<bit
                    reject(f'bit-{8*i+bit}',replace(fn,data=bytes(z)))
            for j,(i,t,s) in enumerate(fn.refs):
                def edit(r):return replace(fn,refs=fn.refs[:j]+(r,)+fn.refs[j+1:])
                reject(f'type-{i}',edit((i,t^1,s)))
                reject(f'site-{i}',edit((i+4,t,s)))
                reject(f'drop-{i}',replace(fn,refs=fn.refs[:j]+fn.refs[j+1:]))
                reject(f'duplicate-{i}',replace(fn,refs=fn.refs+(fn.refs[j],)))
                reject(f'symbol-{i}',s={**symbols,s:number(symbols[s])+4})
                if t==7:
                    reject(f'alias-{i}',edit((i,t,'alias')),dict(symbols,alias=symbols[s]))
                    for displacement in (-1,1,65536):
                        reject(f'index-{i}-{displacement}',s={**symbols,s:number(symbols[s])+displacement})
                    if s in ('defaultAmbient','worldAmbient','modelAmbient','worldDirectional','scaledAmbient','scaledDirectional'):
                        for n in (-4,4):
                            z=bytearray(fn.data)
                            z[i:i+2]=((int.from_bytes(z[i:i+2],'little')+n)&65535).to_bytes(2,'little')
                            reject(f'component-{i}-{n}',replace(fn,data=bytes(z)))
            reject('order',replace(fn,refs=fn.refs[::-1]))
            found[key]=dict(pc=row['pc'],words=len(fn.data)//4,targets=stats['targets'],
                            loaded=linked,rejected=fails,raw=sha(fn.data))
    finally:data.images.clear()
    require(len(found)==len(lighting.ENTRIES),'not all owners were checked')
    doc=dict(script=sha(Path(__file__).read_bytes()),decoder=sha(Path(lighting.__file__).read_bytes()),
             owners=found,tag=tag,rejections=sum(len(r['rejected']) for r in found.values()))
    save(HERE/('light-controls-'+tag+'.json'),doc,'--write' in sys.argv)
    print(tag,len(found),'complete functions',doc['rejections'],'corruptions rejected')
if __name__=='__main__':run(sys.argv[1])
