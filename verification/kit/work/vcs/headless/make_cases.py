"""Build a standalone CPU probe from *verified C++ output*, never from game code bytes.
Run on the PC at the repository root. No boot image, save, or emulator writes.
"""
import argparse, hashlib, json, random, struct, sys
from pathlib import Path
if not __debug__:
    raise RuntimeError('Assertions required')
ROOT=Path(__file__).resolve().parents[3]
sys.path[:0]=[str(ROOT/'work/vcs/engine/clean/tools'),str(ROOT/'work/vcs/engine/reconstructed')]
from reference import parse, Reference, BASE, OUT
from stock_vm import Program,Machine

PCS={'overlapSphereBox':0x088b11e0,'lookupSubcell':0x08954b84,'searchSpan':0x08abf608,'insertSpan':0x08abfcd4}
ADDR=0x08900000
DATA=ADDR+0x2000
U=lambda n:struct.pack('<I',n)
sha=lambda b:hashlib.sha256(b).hexdigest()

def verified(build):
    # Only self-contained leaf routines. No GP, external calls or linked state.
    folder=OUT/f'build-{build:04}'
    audit=json.loads((OUT/f'audit/v2-build-{build:04}.json').read_bytes())
    assert audit['build']==folder.name
    assert audit['linked']==['08804000','0880c000']
    assert audit['columns'][:4]==['name','stock','compiled','exact']
    assert json.loads((folder/'reproduction.json').read_bytes())['mismatches']==[]
    data=(folder/'functions.json').read_bytes()
    assert sha(data)==audit['pins']['functions']
    rows={int(r['pc'],16):r for r in json.loads(data)}
    ref=Reference()
    functions={}
    for base in (BASE,BASE+0x8000):
        blob=(folder/f'link-{base:08x}/slice.elf').read_bytes()
        section,=[s for s in parse(blob) if s.name=='.text']
        for name,pc in PCS.items():
            r=rows[pc]
            assert r['name']==name and r['exact'] and not r['relocations']
            n=r['stock']
            assert audit['rows'][r['pc']][:4]==[name,n,n,True]
            offset=pc-BASE
            j=section.offset+offset+base-section.addr
            body=blob[j:j+n]
            assert len(body)==n and sha(body)==r['bound_sha256']==r['compiled_sha256']
            assert body==ref.text[offset:offset+n] and functions.setdefault(name,body)==body
    return functions

def cases(seed):
    # Every row is also executed on the existing lifted US instruction model.
    rng=random.Random(seed)
    engine=Program()
    mem=bytearray()
    rows=[]
    def add(data):
        mem.extend(bytes(-len(mem)%16))
        addr=DATA+len(mem)
        mem.extend(data)
        return addr
    def ptr(addr,value):struct.pack_into('<I',mem,addr-DATA,value)
    def record(name,x,y,z,result,change=0):
        rows.append((name,x,y,z,result,change))
    box=add(struct.pack('<8f',-5,-6,-7,0,5,6,7,0))
    for i in range(256):
        r=i%8/2
        a=[rng.randint(-18,18)/2 for _ in range(3)]
        if i<72:
            axis=i%3
            a=[0.,0.,0.]
            a[axis]=(5+axis+r+((i//6)%3-1)*0.25)*(-1 if i%6<3 else 1)
        expect=int(all(abs(x)<=5+k+r for k,x in enumerate(a)))
        record('overlapSphereBox',add(struct.pack('<4f',*a,r)),box,0,expect)
    # A sorted subcell directory with a real, nonmatching end sentinel.
    world=add(bytes(32));table=add(bytes(720));ptr(world+24,table)
    keys=[(i,j) for i in range(1,33) for j in (0,2,7)]
    subs=add(bytes(48*(len(keys)+1)))
    ptr(table+712,len(keys));ptr(table+716,subs)
    lut={}
    for n,key in enumerate(keys+[(65535,255)]):
        p=subs+n*48
        struct.pack_into('<H',mem,p-DATA+12,key[0])
        mem[p-DATA+28]=key[1]
        lut[key]=p
    for i in range(36):
        for j in (0,1,2,5,7,8):
            record('lookupSubcell',world,i,j,lut.get((i,j),0))
    # A balanced free-span tree, including requests at each size boundary.
    sizes=[64*n for n in range(1,32)]
    blocks={n:add(U(n)+bytes(28)) for n in sizes}
    def tree(ns):
        if not ns:return 0
        m=len(ns)//2;p=blocks[ns[m]]
        ptr(p+8,tree(ns[:m]));ptr(p+12,tree(ns[m+1:]))
        return p
    root=tree(sizes)
    for n in [0,1,12,13,4096]+[s-8+d for s in sizes for d in (-1,0,1)]:
        record('searchSpan',root,n,0,next((blocks[s] for s in sizes if s>=n+8),0))
    # Empty tree, left, right and equal-size insertions. Check both ownership links.
    for i in range(64):
        parent=add(U(128)+bytes(28))
        owner=add(U(0 if i%4==0 else parent))
        size=(128,64,192,128)[i%4]
        node=add(U(size)+U(0)+b'\xff'*12+bytes(12))
        target=owner if i%4==0 else parent+(8 if size<128 else 12)
        record('insertSpan',node,owner,0,0,target)
    m=Machine(engine,DATA,len(mem)+0x4000)
    m.mem[:len(mem)]=mem
    for name,x,y,z,result,change in rows:
        got=m.run(PCS[name],x,y,z)
        if change:
            assert m.load(change)==x and m.load(x+16)==change and m.load(x+8)==m.load(x+12)==0
        else:assert got==result,(name,hex(x),y,z,hex(got),hex(result))
    return mem,rows

def probe(funcs,mem,rows,loops,negative):
    # Fixed-address standalone ELF. PSP imports provide clock readback, test
    # output and exit only. The game, file streams and host renderer are absent.
    buf=bytearray(0x2000)+mem
    def put(off,payload):
        assert off+len(payload)<=len(buf)
        buf[off:off+len(payload)]=payload
    loc={}
    pos=0x1000
    for name,body in funcs.items():
        loc[name]=ADDR+pos
        put(pos,body)
        pos+=(len(body)+15)&~15
    assert pos<=0x2000
    buf.extend(bytes(-len(buf)%16))
    first=ADDR+len(buf)
    for i,(name,x,y,z,result,change) in enumerate(rows):
        if negative and i==len(rows)//4:result^=1
        buf.extend(struct.pack('<6I',x,y,z,result,change,loc[name]))
    end=ADDR+len(buf)
    entry=ADDR+0x400
    libs=[('scePower',[0x737486f2,0xfdb5bfe9]),('IoFileMgrForUser',[0x54f5fb11]),('LoadExecForUser',[0x05572a5f])]
    for i,(name,nids) in enumerate(libs):
        off=0x100+i*0x50
        put(off,name.encode()+b'\0')
        put(off+0x18,b''.join(map(U,nids)))
        put(off+0x28,(U(0x03e00008)+U(0))*len(nids))
        put(0x60+i*20,struct.pack('<IHHBBHII',ADDR+off,0x4001,0x4001,5,0,len(nids),ADDR+off+0x18,ADDR+off+0x28))
    put(0,struct.pack('<HH28s5I',0,0x100,b'VCSBench',0,0,0,ADDR+0x60,ADDR+0x60+60))
    put(0x240,b'emulator:\0')
    put(0x260,struct.pack('<8f',1,2,3,4,5,6,7,8))
    words=[];labels={};fix=[]
    def emit(*v):words.extend(v)
    def li(r,n):emit(0x3c000000|(r<<16)|(n>>16),0x34000000|(r<<21)|(r<<16)|(n&65535))
    def call(off):emit(0x0c000000|((ADDR+off)>>2),0)
    def label(name):labels[name]=len(words)
    def branch(a,b,name,eq=False):
        fix.append((len(words),name))
        emit((0x10000000 if eq else 0x14000000)|(a<<21)|(b<<16),0)
    emit(0x27bdffc0)
    li(4,333);li(5,333);li(6,166);call(0x128);call(0x130)
    li(8,333);branch(2,8,'clock')
    # Synthetic VFPU control: dot([1,2,3,4],[5,6,7,8]) == 70 exactly.
    li(4,ADDR+0x260)
    emit(0xd8800000,0xd8810010,0x64818082,0x48620002,0)
    li(8,0x428c0000);branch(2,8,'vfpu')
    li(18,loops);li(17,end)
    label('repeat');li(16,first)
    label('next')
    # s0 points to a 24-byte case: three args, return value, owner or zero, callee.
    emit(0x8e040000,0x8e050004,0x8e060008,0x8e190014,0x0320f809,0)
    emit(0x8e080010,0x8e09000c)
    branch(8,0,'store')
    branch(2,9,'value')
    branch(0,0,'advance',True)
    label('store')
    emit(0x8e0a0000,0x8d0b0000)
    branch(10,11,'owner')
    emit(0x8d4b0010);branch(8,11,'owner')
    emit(0x8d4b0008,0x8d4c000c,0x016c5825)
    branch(11,0,'owner')
    # Restore the changed links so every repeat starts from the same tree.
    emit(0xad000000,0x240bffff,0xad4b0008,0xad4b000c,0xad4b0010)
    label('advance');emit(0x26100018);branch(16,17,'next')
    emit(0x2652ffff);branch(18,0,'repeat')
    tag=sha(buf)[:12]
    for i,name in enumerate(('ok','clock','vfpu','value','owner')):
        label(name)
        msg=f'VCS-{name}-{tag}-{len(rows)}x{loops}\n'.encode()
        at=0x280+64*i
        put(at,msg)
        li(6,ADDR+at);li(7,len(msg));branch(0,0,'report',True)
    label('report');li(4,ADDR+0x240);li(5,2)
    emit(0x00004021,0x00004821);call(0x178);call(0x1c8)
    emit(0x1000ffff,0)
    for i,l in fix:words[i]|=(labels[l]-i-1)&65535
    code=b''.join(map(U,words));assert len(code)<0xc00
    put(0x400,code)
    # ELF32 MIPS. Module header resides at the first byte of the load segment.
    strs=b'\0.rodata.sceModuleInfo\0.text\0.shstrtab\0'
    off=0x1000
    names=off+len(buf)
    sh=(names+len(strs)+3)&~3
    hdr=struct.pack('<16sHHIIIIIHHHHHH',b'\x7fELF\x01\x01\x01',2,8,1,entry,52,sh,0x10a23001,52,32,1,40,4,3)
    ph=struct.pack('<8I',1,off,ADDR,off,len(buf),len(buf),7,4096)
    def section(name,kind,flags,addr,offset,size):
        return struct.pack('<10I',strs.index(name),kind,flags,addr,offset,size,0,0,4 if addr else 1,0)
    elf=(hdr+ph).ljust(off,b'\0')+buf+strs
    elf=elf.ljust(sh,b'\0')+bytes(40)+section(b'.rodata',1,2,ADDR,off,52)+section(b'.text',1,7,ADDR+52,off+52,len(buf)-52)+section(b'.shstrtab',3,0,0,names,len(strs))
    return elf,f'VCS-{"value" if negative else "ok"}-{tag}-{len(rows)}x{loops}'

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--build',type=int,default=112)
    parser.add_argument('--dest',type=Path,required=True)
    a=parser.parse_args()
    funcs=verified(a.build);mem,rows=cases(333)
    a.dest.mkdir(parents=True,exist_ok=True)
    info={'build':a.build,'cases':{k:sum(r[0]==k for r in rows) for k in funcs},
          'sha256':{k:sha(b) for k,b in funcs.items()},'tests':{}}
    tasks=[('smoke',1,False,rows),('negative',1,True,rows),('batch',512,False,rows)]
    # Split by independent input family. Keep the combined smoke case to catch
    # register or memory state that might leak from one family to another.
    tasks.extend(('family-'+name,1,False,[r for r in rows if r[0]==name]) for name in funcs)
    for label,loops,negative,subset in tasks:
        elf,expected=probe(funcs,mem,subset,loops,negative)
        (a.dest/(label+'.elf')).write_bytes(elf)
        info['tests'][label]=dict(sha256=sha(elf),expected=expected,loops=loops)
    (a.dest/'cases.json').write_text(json.dumps(info,indent=2)+'\n')
    print(info['cases'],info['tests']['smoke'])
if __name__=='__main__':main()
