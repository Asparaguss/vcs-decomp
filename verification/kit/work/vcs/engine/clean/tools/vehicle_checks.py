"""US vehicle selector table. Mutations never enter the source or the build."""
from families import *
import jump_tables,re,sys

OWNER='sessionVehicleAllowed'
UNIT='session_unlock/session_unlock.cpp'
def run(tag):
    assert re.fullmatch(r'(?:stage[0-9]+-[0-9]+|build-[0-9]{4,})',tag)
    full=tag.startswith('build')
    folder=OUT/tag if full else OUT/'iteration'/tag
    if full:verified(int(tag[6:]))
    root=OUT/'source-snapshots'/tag/'src' if full else ROOT/'src'
    row=next(q for q in read(folder/'functions.json') if q['name']==OWNER)
    assert row['exact'] and row['unit']==UNIT
    cfg=read(root/'session_unlock/unit.json')
    symbols={k:int(p,16) for k,p in {**cfg['functions'],**cfg['imports']}.items()}
    raw=(folder/row['object']).read_bytes()
    if full:assert sha(raw)==read(folder/'raw-hashes.json')[row['object']]
    ref=Reference()
    def extract(obj=raw,names=symbols):
        return jump_tables.extract(ref,Elf(obj),UNIT,names,{OWNER})
    bodies,tables=extract()
    assert tables[OWNER]==read(folder/'tables.json')[OWNER]
    assert sha(bodies[OWNER].body)==row['compiled_sha256']
    entry=tables[OWNER]
    assert entry['address']==0x08b84538 and entry['bytes']==424 and entry['pc']==0x08aeecf8
    elf=Elf(raw)
    text=elf.names['.text'].offset+bodies[OWNER].offset
    data=elf.names['.rodata'].offset+entry['local_offset']
    rel=elf.names['.rel.rodata'].offset
    bad=[]
    def reject(k,obj=raw,names=symbols):
        try:extract(obj,names)
        except Reject as err:bad.append([k,str(err)])
        else:raise AssertionError(k)
    def flip(k,site,bit):
        obj=bytearray(raw)
        obj[site+bit//8]^=1<<(bit%8)
        reject(k,bytes(obj))
    for pos in [*range(264,308,4),324,328]:
        for bit in range(32):flip(f'op {pos}.{bit}',text+pos,bit)
    for i in range(106):
        flip(f'target {i}',data+i*4,2)
        flip(f'kind {i}',rel+i*8+4,0)
        flip(f'section {i}',rel+i*8+4,8)
        if i:
            a=rel+i*8
            swapped=raw[:a-8]+raw[a:a+8]+raw[a-8:a]+raw[a+8:]
            reject(f'order {i}',swapped)
    for name in [OWNER,entry['alias']]:
        for delta in [-4,4]:reject(name+str(delta),names={**symbols,name:symbols[name]+delta})
    return dict(unit=UNIT,object=sha(raw),entry=entry,rejected=bad,checker=filehash(Path(jump_tables.__file__)))
if __name__=='__main__':
    r=run(sys.argv[1])
    path=OUT/'iteration'/f'vehicle-primary-{sys.argv[1]}.json'
    if '--write' in sys.argv:dump(path,r)
    assert read(path)==r
    print(len(r['rejected']),'primary rejections for',sys.argv[1])
