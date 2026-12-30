"""Lifted US model instance, geometry, material and palette lifetime checks.
Service stubs isolate the ownership protocol from the actual allocator and I/O.
"""
from packed_checks import Guest,Program
from families import *
from itertools import product
import sys

LEVEL=0x08bf0200
GEO=0x08bf0400
SKIN=0x08bf0800
ROWS=0x08bf0900
ITEMS=0x08bf1000
ENTRY=0x08bf1100
ATTACHMENT=0x08bf1600
OWNER=0x08bf1800
FRAME=0x08bf2100
BASE_ALLOC=0x08c10000
GUARD=16

class Scene(Guest):
    def __init__(self,program,symbols):
        super().__init__(program,0x08ba0000,0x100000)
        self.r[28]=0x08bb1d60
        self.symbols=symbols
        self.next=BASE_ALLOC
        self.blocks={}
        self.events=[]
        self.freed={}
        self.fields={}
        self.owned={}
        self.handled={}
        def hook(name,count,fn):
            addr=symbols[name]
            assert addr not in self.hooks
            self.handled[addr]=name
            def wrapped(vm):
                args=vm.r[4:4+count]
                answer=fn(*args) or 0
                vm.r[2]=answer&0xffffffff
                self.events.append([name,*args,answer])
            self.hooks[addr]=wrapped
        hook('allocateImage',2,self.allocate)
        hook('releaseImage',2,self.deallocate)
        hook('fillBytes',3,self.fill)
        hook('copyList',3,self.copy)
        hook('retainField',3,self.register)
        hook('forgetField',2,self.forget)
    def allocate(self,heap,n):
        assert heap==self.symbols['mainHeap'] and 0<=n<=0x2000
        addr=self.next+GUARD
        self.next=addr+((n+15)&~15)+GUARD
        self.blocks[addr]=n
        self.put(addr-GUARD,b'\x6b'*GUARD+b'\xcc'*n+b'\x6d'*GUARD)
        return addr
    def deallocate(self,heap,addr):
        assert heap==self.symbols['mainHeap'] and addr in self.blocks and addr not in self.freed
        self.freed[addr]=self.blocks[addr]
        assert addr+20 not in self.fields
    def fill(self,addr,byte,n):
        assert n==self.blocks[addr] and not byte
        self.put(addr,bytes(n));return addr
    def copy(self,addr,src,n):
        assert self.blocks[addr]==n
        self.put(addr,self.get(src,n));return addr
    def register(self,field,kind,optional):
        assert kind==2 and optional==1 and field not in self.fields
        self.fields[field]=self.load(field)
    def forget(self,field,kind):
        assert kind==2 and self.fields.pop(field)==self.load(field)
    def guards(self):
        for addr,size in self.blocks.items():
            assert self.get(addr-GUARD,GUARD)==b'\x6b'*GUARD
            assert self.get(addr+size,GUARD)==b'\x6d'*GUARD
    def invoke(self,name,*args):
        return self.run(self.symbols[name],*args,budget=100000)
    def store(self,p,x,n=4):
        if BASE_ALLOC<=p<self.next:
            assert any(q<=p and p+n<=q+size and q not in self.freed for q,size in self.blocks.items()),(hex(p),n)
            if n==4 and x in self.blocks:self.owned.setdefault(p,[]).append(x)
        super().store(p,x,n)

def load_source(m,count,has_skin,refs):
    m.store(LEVEL,0x08240001)
    m.store(LEVEL+16,0x309224)
    m.store(LEVEL+20,GEO)
    m.store(LEVEL+36,0x0895bba4)
    m.store(LEVEL+40,0x04120023)
    m.store(LEVEL+44,0x08bf1400)
    m.store(GEO,8)
    m.store(GEO+8,2,2)
    m.store(GEO+12,ITEMS)
    m.store(GEO+16,count)
    m.store(GEO+20,16)
    m.store(GEO+24,SKIN if has_skin else 0)
    m.store(GEO+32,128)
    m.put(GEO+36,bytes((11*i+5)%256 for i in range(124)))
    m.store(OWNER+80,7)
    for i in range(count):
        entry=ENTRY+32*i
        m.store(ITEMS+4*i,entry)
        m.store(entry,OWNER)
        m.store(entry+4,0xff8040c0+i)
        m.store(entry+8,refs)
        attachment=ATTACHMENT+32*i if i%2==0 else 0
        m.store(entry+12,attachment)
        if attachment:
            for j,u in enumerate([i,OWNER,0x3f800000,4]):m.store(attachment+j*4,u)
    if has_skin:
        m.store(SKIN,3)
        m.store(SKIN+12,ROWS)
        m.put(ROWS,bytes((97*i+31)&255 for i in range(192)))

def clone(program,symbols,mode,count,skin,refs):
    m=Scene(program,symbols)
    load_source(m,count,skin,refs)
    orig=m.get(LEVEL,52)
    header=m.get(GEO,160)
    deep=bool(mode&255)
    target=m.invoke('cloneLevel',LEVEL,mode)
    assert m.blocks[target]==52 and m.get(target,1)==orig[:1]
    assert m.get(target+2,2)==orig[2:4] and m.load(target+4)==0
    assert m.get(target+8,12)==orig[8:20]
    assert m.get(target+36,12)==orig[36:48] and m.get(LEVEL,52)==orig
    geom=m.load(target+20)
    assert m.fields=={target+20:geom}
    assert (geom!=GEO)==deep and m.invoke('levelData',target)==geom+48
    palette=[]
    attachments=[]
    if deep:
        assert m.blocks[geom]==160 and m.get(geom+32,128)==header[32:]
        assert m.load(geom+8,2)==1 and m.load(geom+16)==count
        assert m.get(GEO,160)==header
        ptr=m.load(geom+12)
        assert bool(ptr)==bool(count)
        if ptr:assert m.blocks[ptr]==64 and m.load(geom+20)==16
        for i in range(count):
            old=ENTRY+32*i
            new=m.load(ptr+4*i)
            assert m.blocks[new]==16 and m.get(new,8)==m.get(old,8) and m.load(new+8)==refs+1
            prev=m.load(old+12);now=m.load(new+12)
            if prev:
                assert now!=prev and m.blocks[now]==16 and m.get(now,16)==m.get(prev,16)
                attachments.append(now)
            else:assert not now
        assert m.load(OWNER+80)==7+len(attachments)
        if skin:
            palette_header=m.load(geom+24)
            assert m.blocks[palette_header]==52 and m.load(palette_header)==3
            slot=palette_header+12
            palette=m.owned[slot]
            assert len(palette)==2 and len(set(palette))==2
            assert [m.blocks[x] for x in palette]==[192,192]
            assert m.load(slot)==palette[-1]
            assert m.get(palette[0],192)==b'\xcc'*192 and m.get(palette[1],192)==m.get(ROWS,192)
        else:assert m.load(geom+24)==0
    else:
        assert list(m.blocks)==[target] and m.load(GEO+8,2)==3
        assert m.load(OWNER+80)==7
    # Binding the same geometry is a no-op, even with a nonzero third argument.
    snapshot=m.get(geom,160)
    assert m.invoke('setLevelGeometry',target,geom,1)==target and m.get(geom,160)==snapshot
    assert m.invoke('releaseLevel',target)==1 and target in m.freed
    assert not m.fields and m.get(LEVEL,52)==orig and m.get(GEO,160)==header
    assert (geom in m.freed)==deep
    if palette:assert all(a not in m.freed for a in palette)
    if deep and refs==0 and not skin:assert m.blocks==m.freed
    if not deep:assert m.blocks==m.freed
    m.guards()
    return dict(mode=mode,materials=count,skin=skin,initial_entry_refs=refs,
                calls=m.events,blocks=len(m.blocks),freed=len(m.freed),
                outstanding=[dict(address=hx(p),bytes=n) for p,n in m.blocks.items() if p not in m.freed],
                row_pointers=[hx(p) for p in palette],visited=sorted(m.visited))

def extra(program,symbols):
    cases=[]
    for count,present in product((0,1,3,16),(False,True)):
        m=Scene(program,symbols)
        source=bytes((a*63+17)&255 for a in range(count*64))
        m.put(ROWS,source)
        assert m.invoke('startPalette',SKIN,count,ROWS if present else 0)==1
        data=m.load(SKIN+12)
        assert m.load(SKIN)==count and m.blocks=={data:count*64}
        assert m.get(data,len(source))==(source if present else b'\xcc'*len(source))
        m.guards()
        cases.append(dict(test='palette',count=count,present=present,sha=sha(m.get(data,len(source)))))
    m=Scene(program,symbols)
    m.store(FRAME+8,FRAME+8)
    m.store(FRAME+12,FRAME+8)
    m.store(FRAME+152,FRAME)
    m.invoke('initializeBase_0897317c',LEVEL,FRAME)
    assert m.load(FRAME+8)==m.load(FRAME+12)==LEVEL+8 and m.load(LEVEL+4)==FRAME
    snapshot=m.get(LEVEL,16)
    m.invoke('detachLevelFrame',LEVEL)
    assert m.load(FRAME+8)==m.load(FRAME+12)==FRAME+8 and m.get(LEVEL,16)==snapshot
    cases.append(dict(test='unlink-without-clearing-parent',frame=hx(FRAME)))
    for i,limit,expected in [(0,1,0),(2,2,-1),(2,3,2),(8999,9000,8999),(9000,9001,-1)]:
        m=Scene(program,symbols)
        m.store(symbols['models'],ITEMS)
        m.store(symbols['modelCount'],limit)
        m.store(ITEMS+i*4,GEO)
        m.invoke('setLevelModel',LEVEL,GEO)
        assert m.load(LEVEL+40,2)==expected&65535
        cases.append(dict(test='model-slot',index=i,count=limit,result=expected))
    return cases

def check(n):
    sym={k:int(p,16) for k,p in read(OUT/f'build-{n:04d}/symbols.json').items()}
    targets=verified(n)
    program=Program()
    trials=[clone(program,sym,*args) for args in product((0,1,2,256,257),(0,1,3),(False,True),(0,1))]
    more=extra(program,sym)
    bodies={p for r in trials for p in r['visited']} & registry().keys()
    unknown=bodies-targets.keys()
    assert not unknown or unknown=={0x0895b68c}
    assert [sym[k] in bodies for k in ('cloneLevel','startPalette','setLevelGeometry','destroyGeometry','dropInstance','releaseLevel')]==[True]*6
    paired=[r for r in trials if r['row_pointers']]
    assert len(paired)==18
    for r in paired:
        assert len(r['row_pointers'])==2
        if not r['initial_entry_refs']:
            assert [b['bytes'] for b in r['outstanding']]==[52,192,192]
    return dict(revision=n,trials=trials,more=more,lifted_sha256=sha(program.source),
        matched={hx(p):targets[p]['stock_sha256'] for p in sorted(bodies-unknown)},
        original_only=sorted(hx(p) for p in unknown),
        scope='Lifted US code, synthetic geometry, traced ownership with explicit hooks. No GPU or live heap claim.',
        hooks=sorted(set(e[0] for r in trials for e in r['calls'])),replaced_row_pointers=len(paired))

if __name__=='__main__':
    n=int(sys.argv[1])
    doc=check(n)
    out=ROOT_FAMILY/f'level-checks-{n:04d}.json'
    if '--write' in sys.argv and not out.exists():dump(out,doc)
    assert read(out)==doc
    print(len(doc['trials']),'clone/release cycles',len(doc['more']),'auxiliary cases',len(doc['matched']),
          'matched helpers',doc['original_only'],'stock only',doc['replaced_row_pointers'],'second row allocations')
