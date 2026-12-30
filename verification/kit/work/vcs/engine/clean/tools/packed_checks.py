"""Lifted US checks of radar vertex/index/GE buffers and channel mask order."""
from families import *
import sys
sys.path.insert(0,str(ROOT.parent/'reconstructed'))
from stock_vm import Machine,Program,bits,fp
from itertools import product

class Guest(Machine):
    def get(self,p,n):
        i=self.offset(p,1)
        assert i+n<=len(self.mem)
        return bytes(self.mem[i:i+n])
    def put(self,p,data):
        i=self.offset(p,1)
        assert i+len(data)<=len(self.mem)
        self.mem[i:i+len(data)]=data

def grid(engine,symbols,active,pos):
    m=Guest(engine,0x08ba0000,0x500000)
    m.r[28]=0x08bb1d60
    start=0x08c04000
    dest=0x08c05000
    geo=symbols['geDisplay']
    heap=symbols['sceneHeap']
    m.store(geo,start)
    m.store(heap+0x12d,active,1)
    m.put(pos-4,b'\xa7'*(0x4390+8))
    m.put(start-4,b'\x5c'*56)
    m.put(dest-4,b'\xd1'*100)
    assert m.run(symbols['buildGrid'],pos,budget=25000)==pos
    expected=bytearray(b'\xa7'*0x4390)
    expected[0]=0
    struct.pack_into('<IIII',expected,4,0,0,0,0xff0000ff)
    for k,i,j in product(range(2),range(17),range(17)):
        p=20+28*((17*k+i)*17+j)
        expected[p:p+2]=bytes([i*8,j*8])
        def xy(cell):return bits(2*cell+(fp(.015) if cell==16 else 0))
        struct.pack_into('<III',expected,p+16,xy(i),xy(j),0)
    strip=[]
    for row in range(16):
        for col in (range(16,-1,-1) if row&1 else range(17)):
            i=row*17+col
            strip.extend([i,i+17])
    assert len(strip)==544 and max(strip)==288
    struct.pack_into('<544H',expected,0x3f50,*strip)
    assert m.get(pos-4,0x4398)==b'\xa7'*4+expected+b'\xa7'*4
    hooks=[]
    def hook(name,count,fn):
        def call(vm):
            args=vm.r[4:4+count]
            hooks.append([name,*args])
            vm.r[2]=fn(*args) or 0
        m.hooks[symbols[name]]=call
    def activate(h,flag):
        assert not active and h==heap and flag==0
        m.store(h+0x12d,1,1)
    def allocate(h,size):
        assert h==heap and size==28
        return dest+64*(sum(row[0]=='allocateImage' for row in hooks)-1)
    def copy(dst,src,n):
        assert dst in (dest,dest+64) and src==start+(dst-dest)//64*24 and n==24
        m.put(dst,m.get(src,n))
        return dst
    def cursor(obj,where,n):
        assert where in (dest+24,dest+64+24) and n==4
        m.store(obj,where)
        return obj
    hook('activateSceneHeap',2,activate)
    hook('allocateImage',2,allocate)
    hook('copyList',3,copy)
    hook('openCursor',3,cursor)
    m.run(symbols['buildGridLists'],pos)
    assert [r[0] for r in hooks]==['activateSceneHeap']*(1-active)+['allocateImage','copyList','openCursor']*2
    assert m.load(geo)==start+48
    for k in range(2):
        index=pos+0x3f50
        vertex=pos+20+28*289*k
        def addr(p,t):return [0x10000000|((p>>24&15)<<16),(t<<24)|(p&0xffffff)]
        ordered=[0x120011e1,*addr(index,2),*addr(vertex,1),0x04040220]
        data=struct.pack('<6I',*ordered)
        assert m.get(start+24*k,24)==data
        assert m.get(dest+64*k-4,36)==b'\xd1'*4+data+struct.pack('<I',0x0b000000)+b'\xd1'*4
        struct.pack_into('<I',expected,4+4*k,dest+64*k)
    assert m.load(geo+20)==(vertex>>24&15)<<16
    struct.pack_into('<I',expected,12,28)
    assert m.get(pos-4,0x4398)==b'\xa7'*4+expected+b'\xa7'*4
    assert m.load(start-4)==m.load(start+48)==0x5c5c5c5c
    return dict(pos=hx(pos),activated=not active,hooks=hooks,grid_sha256=sha(expected),
                packets=list(struct.unpack('<12I',m.get(start,48))),indices=544,vertices=578)

def channels(engine,symbols):
    m=Guest(engine,0x08bf0000,0x20000)
    out,inp,dst,cursor=[0x08bf0000+i for i in (0x300,0x400,0x500,0x600)]
    values=[-32768,32767,0x100,-255,-1,0,17,-0x302,0x46aa,-0x12aa]
    wire=[(1,0),(2,1),(16,4),(32,5),(64,6),(128,7),(4,2),(8,3),(512,8),(256,9)]
    current=struct.pack('<BB10h',0xb8,0x61,*values)
    m.put(inp,current)
    transcript=bytearray()
    for mask in range(1024):
        offset=2+(mask%3)
        packet=bytearray(b'\xa9'*32)
        struct.pack_into('<H',packet,0,offset)
        m.put(out,packet)
        m.run(symbols['writeChannels'],out,inp,0x7312,mask)
        selected=[i for v,i in wire if mask&v]
        payload=struct.pack('<H'+'h'*len(selected),mask,*(values[i] for i in selected))
        struct.pack_into('<H',packet,0,offset+len(payload))
        packet[offset:offset+len(payload)]=payload
        assert m.get(out,32)==packet and m.get(inp,22)==current
        transcript.extend(packet)
        expected=bytearray(b'\x7e'*22)
        m.put(dst,expected)
        m.store(cursor+4,out+offset)
        m.run(symbols['readChannels'],cursor,dst)
        for i in selected:struct.pack_into('<h',expected,2+2*i,values[i])
        assert m.get(dst,22)==expected and m.load(cursor+4)==out+offset+len(payload)
    trials=0
    for mask in range(1024):
        previous=bytearray(current)
        for bit,i in wire:
            if mask&bit:previous[2+2*i]^=1
        m.put(dst,previous)
        for group in range(16):
            flags=0
            wanted=0
            for i,(flag,allowed) in enumerate(((0x20,3),(0x10,0x330),(0x08,0xc0),(0x80,12))):
                if group>>i&1:flags|=flag;wanted|=mask&allowed
            m.store(inp,flags,1)
            got=m.run(symbols['changedChannels'],inp,dst)
            assert got==wanted&255
            transcript.append(got)
            trials+=1
    assert not m.external
    return dict(packet_pairs=1024,comparison_trials=trials,transcript_sha256=sha(transcript),
                wire_order=[list(row) for row in wire],truncated_by_change_detector=[0x200,0x100])

def check(n):
    engine=Program()
    symbols={k:int(p,16) for k,p in read(OUT/f'build-{n:04d}/symbols.json').items()}
    targets=verified(n)
    names='buildGrid buildGridLists writeChannels readChannels changedChannels'.split()
    proofs={k:targets[symbols[k]]['stock_sha256'] for k in names}
    return dict(revision=n,matched=proofs,lifted_sha256=sha(engine.source),
                channel=channels(engine,symbols),
                radar=[grid(engine,symbols,a,p) for a,p in product((0,1),(0x08bf0000,0x08ffe000,0x09008000))],
                scope='Offline lifted US instructions. Explicit allocator, copy and GE cursor hooks. No GPU execution.')

if __name__=='__main__':
    n=int(sys.argv[1])
    result=check(n)
    target=ROOT_FAMILY/f'packed-{n:04d}.json'
    if '--write' in sys.argv and not target.exists():dump(target,result)
    assert read(target)==result
    print(len(result['radar']),'grids',result['channel']['packet_pairs'],'packets',
          result['channel']['comparison_trials'],'mask comparisons')
