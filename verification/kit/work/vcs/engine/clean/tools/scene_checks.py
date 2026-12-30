"""Offline scene heap, registered listener and slot handoff against lifted US code."""
from world_checks import *
VOLATILE=0x08400000
FIRST=VOLATILE+64
EDRAM=0x04000000
MAIN=0x08f00000
SCENE_BYTES=0x400000
REBOUND=0x09400040
MAIN_BYTES=0x490000

class HeapScene(Scene):
    def __init__(self,program,symbols,ref):
        super().__init__(program,symbols,ref,True)
        self.mem[:0]=bytearray(self.base-VOLATILE+8)
        self.base=VOLATILE-8
        self.mem.extend(bytearray(0x09a00000-self.base-len(self.mem)))
        self.edram=len(self.mem)
        self.mem.extend(bytearray(0x200000))
        self.held=False
        for address,extent in [(VOLATILE,SCENE_BYTES),(MAIN-64,MAIN_BYTES),(REBOUND-64,SCENE_BYTES)]:
            self.put(address-8,b'\xa7'*8)
            self.put(address+extent,b'\x6b'*8)
        def ge(vm):
            self.events.append(['sceGeEdramGetAddr'])
            vm.r[2]=EDRAM
        self.hooks[0x08b7326c]=ge
        self.ids[0x08b7326c]='sceGeEdramGetAddr'
        self.mh=symbols['mainHeap']
        self.scene=FIRST
        self.rings=[]
        self.refuse=False
        for key in ('activateSceneHeap','allocateImage','releaseImage'):
            p=symbols[key]
            self.ids.pop(p); self.hooks.pop(p)
        def acquire(vm):
            channel,base,length=vm.r[4:7]
            assert channel==0
            self.events.append(['getSceneMemory',self.scene-64,SCENE_BYTES,self.refuse])
            assert not self.held
            if not self.refuse:
                self.held=True
                self.store(base,self.scene-64)
                self.store(length,SCENE_BYTES)
            vm.r[2]=int(self.refuse)
        def release(vm):
            assert vm.r[4]==0 and self.held
            self.held=False
            self.events.append(['releaseSceneMemory',0])
            vm.r[2]=0
        for name,f in [('getSceneMemory',acquire),('releaseSceneMemory',release)]:
            pc=symbols[name]
            assert pc not in self.hooks
            self.ids[pc]=name
            self.hooks[pc]=f
    def fill(self,p,value,count):
        assert not value
        if p==EDRAM:assert count==SIZE
        else:
            assert count==CAPACITY*4 and self.scene<=p<=self.scene+SCENE_BYTES-64-count,(hex(p),count)
            self.rings.append(p)
        self.put(p,bytes(count))
        return p
    def start(self,active):
        self.invoke('initPartition',self.mh,MAIN-64,MAIN_BYTES,0)
        if active:self.invoke('activateSceneHeap',self.sh,0)
        self.put(W-8,b'\xa6'*(0x2e00+16))
        for j,value in enumerate((HANDLES,HANDLES,HANDLES+8)):self.store(self.sh+0x130+4*j,value)
        assert self.invoke('constructWorld',W)==W
        assert (NOTIFY in self.visited)==(CALLBACK in self.visited)==active
        self.invoke('allocateWorldRegion',W)
        self.invoke('allocateWorldRegion',W)
    def state(self,h):
        return [self.load(h+4*j) for j in range(9)]+[self.invoke(key,h) for key in ('unchargedSpace','largestSpace')]

    def validate(self,cursor=0):
        for address,extent in [(VOLATILE,SCENE_BYTES),(MAIN-64,MAIN_BYTES),(REBOUND-64,SCENE_BYTES)]:
            assert self.get(address-8,8)==b'\xa7'*8
            assert self.get(address+extent,8)==b'\x6b'*8
        assert self.get(W-8,8)==self.get(W+0x2e00,8)==b'\xa6'*8
        assert self.load(self.sh+0x134)==HANDLES+4 and self.load(HANDLES)==LISTENER
        assert [self.load(LISTENER+i*4) for i in range(5)]==[1,VTABLE,0,CALLBACK,W]
        assert self.load(self.sh+0x12d,1)==1 and self.held
        assert self.load(self.sh+0x12c,1)==0
        assert self.load(W+36)==self.scene
        assert self.load(W+28)==MAIN and self.load(W+32)==MAIN+0x3b6000
        ring=self.load(W+0x5a0)
        assert ring==self.rings[-1]==self.scene+0x2f3e00
        assert self.get(ring,CAPACITY*4)==bytes(4*CAPACITY)
        assert self.get(W+0x5a4,16)==struct.pack('<4I',*([cursor]*4))
        main,scene=self.state(self.mh),self.state(self.sh)
        for data,first,extent,charge,spare in [(main,MAIN,MAIN_BYTES,0x472f80,0x1cc80),
                                                (scene,self.scene,SCENE_BYTES,0x2fbe40,0x103d80)]:
            assert data[0]==extent-56 and data[3]==first-8
            assert data[5]==charge and data[9:]==[spare,spare-8]
            assert data[4]+8==data[7] and data[7]%1024==0
            assert data[2]==first-8+charge
            assert data[2]+spare==data[4]
            assert self.load(data[2])==spare and self.load(data[2]+4)&0x80000000
        return dict(main=main,scene=scene)
    def denied(self,restore):
        self.refuse=True
        before=self.get(self.sh,0x13c)
        self.invoke('activateSceneHeap',self.sh,restore)
        assert self.get(self.sh,0x13c)==before and not self.held
        assert self.events[-1]==['getSceneMemory',self.scene-64,SCENE_BYTES,True]
        self.refuse=False
    def slots(self):
        return [self.load(p+16) for p in (PRIMARY,OUTGOING,INCOMING,GROUP_OUT)]

def cycle(m,active,index,secondary,save,move):
    m.store(m.sh+0x12c,1,1)
    m.denied(0)
    m.start(active)
    before=m.validate()
    assert m.slots()==[FIRST+j*SIZE for j in range(4)]
    assert m.calls('newSemaphore')==[[m.symbols['streamSemaphoreName'],0,1,1,0]]
    assert len(m.calls('getSceneMemory'))==2 and len(m.rings)==1
    m.store(W+24,TABLE)
    m.store(TABLE,RESOURCES)
    m.store(TABLE+0x12c,3)
    for i in range(4):
        for j,value in enumerate((0x1200+i,0x2200+i,0x3200+i)):
            m.store(RESOURCES+12*i+4*j,value)
    m.store(PRIMARY+8,index)
    if secondary:
        m.store(W+0x248,GROUP_OUT)
        m.store(W+0x250,ALT)
        m.store(GROUP_OUT+8,4)
    else:m.store(ALT+8,5)
    main=b'\x37'*SIZE
    other=b'\x4d'*SIZE
    scratch=MAIN+0x3b6000
    m.put(FIRST,main)
    m.put(FIRST+3*SIZE,other)
    m.put(scratch,b'\x78'*SIZE)
    m.put(EDRAM,b'\xcc'*(SIZE+8))
    m.invoke('deactivateSceneHeap',m.sh,save)
    assert not m.held and not m.load(m.sh+0x12d,1)
    assert m.events[-1]==['releaseSceneMemory',0] and len(m.calls('syncImages'))==1
    assert [m.load(m.sh+i) for i in (8,12,16,28,32)]==[0]*5
    assert m.get(EDRAM,SIZE)==(main if save else b'\xcc'*SIZE)
    assert m.get(scratch,SIZE)==(other if secondary else b'\x78'*SIZE)
    for i in range(4):
        assert [m.load(RESOURCES+12*i+j*4) for j in range(3)]==[0x1200+i,0 if i<3 else 0x2203,0x3200+i]
    m.put(VOLATILE,b'\x81'*SCENE_BYTES)
    if move:
        m.scene=REBOUND
        m.put(REBOUND-64,b'\x91'*SCENE_BYTES)
    m.denied(save)
    m.invoke('activateSceneHeap',m.sh,save)
    after=m.validate()
    assert after['main']==before['main']
    assert len(m.rings)==2 and len(m.calls('releaseSceneMemory'))==1
    assert m.slots()==[FIRST+j*SIZE for j in range(4)]
    restore=save and index>0
    assert m.copies==(([[EDRAM,FIRST,SIZE]] if save else [])+
                     ([[scratch,FIRST+3*SIZE,SIZE],[FIRST+3*SIZE,scratch,SIZE]] if secondary else [])+
                     ([[FIRST,EDRAM,SIZE]] if restore else []))
    if restore:assert m.get(FIRST,SIZE)==main
    else:assert m.get(FIRST+32,SIZE-32)==b'\x81'*(SIZE-32)
    assert m.get(EDRAM,SIZE)==(bytes(SIZE) if restore else main if save else b'\xcc'*SIZE)
    assert m.get(EDRAM+SIZE,8)==b'\xcc'*8
    assert m.get(FIRST+3*SIZE,SIZE)==(other if secondary else b'\x81'*SIZE)
    if move:
        assert m.get(REBOUND+32,SIZE-32)==b'\x91'*(SIZE-32)
        assert m.get(REBOUND+3*SIZE,SIZE)==b'\x91'*SIZE
    return dict(preactive=active,column=index,alternate=secondary,save=save,artificial_move=move,
                before=before,after=after,slots=m.slots(),rings=m.rings,copies=m.copies,restored=restore)


def retire(m,start,change,alternate,missing,round_no=None):
    # Rows are artificial. Every non-null payload comes from the same
    # volatile heap as the four slots and the ring. Never intercept a free.
    baseline=m.state(m.sh)
    ring=m.load(W+0x5a0)
    m.store(W+24,TABLE)
    m.store(TABLE,RESOURCES)
    m.store(TABLE+0x12c,4)
    for pos in (0x5a4,0x5a8,0x5ac,0x5b0):
        if round_no is None:m.store(W+pos,start)
        else:assert m.load(W+pos)==start
    # The outgoing directory names two logical sources. Only rows with
    # matching codes may be taken off the resource table.
    group=RESOURCES+0x100
    items=group+0x100
    other=m.load(GROUP_OUT+16)
    remote=other+0x100
    m.store(OUTGOING,1,1);m.store(OUTGOING+28,2)
    m.store(OUTGOING+32,0);m.store(OUTGOING+36,group)
    m.store(group,items);m.store(group+4,2,2)
    for i in range(2):
        m.store(items+8*i,i)
        m.store(items+8*i+4,0x101+i)
    if alternate:
        m.store(GROUP_OUT,1,1);assert other==FIRST+SIZE*3
        m.store(other+32,2);m.store(other+36,remote)
        for i in range(2):
            m.store(remote+8*i,2+i,2);m.store(remote+8*i+4,0x103+i)
    ptr=[]
    cost=[]
    for i,n in enumerate([257,1520,0x10004,0x20000]):
        if missing and i in (1,3):ptr.append(0);cost.append(0);continue
        if round_no is not None:n+=((round_no+1)*(i*53+107))%15007
        p=m.invoke('allocateImage',m.sh,n)
        actual=m.invoke('allocationSize',m.sh,p)
        assert p and actual>=n and p< VOLATILE+SCENE_BYTES-n
        m.put(p,bytes([0x30+i])*n)
        ptr.append(p);cost.append(actual+8)
    charged=m.load(m.sh+20)
    assert charged==baseline[5]+sum(cost)
    tags=[0x101,0x102,0x103,0x104]
    if change:tags[0]=0x201;tags[2]=0x203
    for i in range(4):
        for j,value in enumerate((tags[i],ptr[i],0x40+i)):m.store(RESOURCES+12*i+j*4,value)
    m.store(W+0x260,1)
    m.invoke('retireSlots',W)
    assert not m.load(W+0x260) and not m.load(OUTGOING,1) and not m.load(GROUP_OUT,1)
    queued=[]
    for i in range(4):
        retired=(i<2 or alternate) and tags[i]==0x101+i
        if retired and (ptr[i] or i>=2):queued.append(ptr[i])
        expect=[0,0,0x40+i] if retired else [tags[i],ptr[i],0x40+i]
        assert [m.load(RESOURCES+12*i+4*j) for j in range(3)]==expect
    end=(start+len(queued))&(CAPACITY-1)
    assert m.load(W+0x5b0)==end
    positions=[ring+4*((start+j)&(CAPACITY-1)) for j in range(len(queued))]
    assert [m.load(p) for p in positions]==queued
    m.invoke('retireSlots',W)
    assert m.load(W+0x5b0)==end
    m.store(W+0x260,1)
    m.invoke('flushWindow',W)
    assert [m.load(W+i) for i in (0x5a4,0x5a8,0x5ac)]==[start]*3 and m.load(m.sh+20)==charged
    m.store(W+0x260,0)
    for k in range(1,4):
        m.invoke('flushWindow',W)
        assert [m.load(W+i) for i in (0x5a4,0x5a8,0x5ac)]==[start]*(3-k)+[end]*k
        spent=sum(size for p,size in zip(ptr,cost) if p in queued)
        assert m.load(m.sh+20)==charged-(spent if k==3 else 0)
    assert all(not m.load(p) for p in positions)
    left=m.load(m.sh+20)-baseline[5]
    for i,p in enumerate(ptr):
        if p and p not in queued:assert m.get(p,16)==bytes([0x30+i])*16
    m.invoke('unloadScene',W)
    assert all(m.load(RESOURCES+12*i+4)==0 for i in range(4))
    assert m.state(m.sh)==baseline
    return dict(start=start,changed=change,alternate=alternate,missing=missing,charged=sum(cost),
                delayed=spent,kept_until_unload=left,end=end,queued=queued)

def imports(ref):
    path=OUT/'imports'/'manifest.json'
    assert filehash(path)=='99c85b79d7c44d40ad239cbcc6fb7837e110c577e7ee5002015813f2317ca91b'
    names={q['name']:q['functions'] for q in read(path)['libraries']}
    expected={0x08b735a4:('sceSuspendForUser',0xa14f40b2,'sceKernelVolatileMemTryLock'),
              0x08b735ac:('sceSuspendForUser',0xa569e425,'sceKernelVolatileMemUnlock'),
              0x08b7326c:('sceGe_user',0xe47e40e4,'sceGeEdramGetAddr')}
    observed={}
    for pos in range(0,len(ref.data('.lib.stub')),20):
        name,version,flags,length,nv,count,nids,addr=struct.unpack_from('<IHHBBHII',ref.data('.lib.stub'),pos)
        lib=ztext(ref.data('.rodata.sceResident'),name-ref.byname['.rodata.sceResident'].addr)
        for i in range(count):
            pc=BASE+addr+8*i
            if pc not in expected:continue
            nid=word(ref.data('.rodata.sceNid'),nids-ref.byname['.rodata.sceNid'].addr+i*4)
            assert expected[pc]==(lib,nid,names[lib][i]) and hx(pc) not in observed
            observed[hx(pc)]=dict(library=lib,name=names[lib][i],nid=hx(nid))
    assert len(observed)==3
    return observed

def replay(n):
    path=OUT/f'build-{n:04d}'
    symbols={k:int(p,16) for k,p in read(path/'symbols.json').items()}
    targets=verified(n)
    ref=Reference()
    engine=Program()
    visited=set()
    used=set()
    def note(m):
        visited.update(m.visited)
        used.update(m.ids[p] for p in m.external)
    providers=imports(ref)
    assert symbols['getSceneMemory']==0x08b735a4 and symbols['releaseSceneMemory']==0x08b735ac
    cases=[]
    for args in product((False,True),(-1,0,1,39),(False,True),(False,True),(False,True)):
        m=HeapScene(engine,symbols,ref)
        cases.append(cycle(m,*args))
        note(m)
    m=HeapScene(engine,symbols,ref)
    m.start(False)
    start=m.validate()
    matrix=[retire(m,*args) for args in product((0,5,8190,8191),(0,1),(0,1),(0,1))]
    assert start==m.validate()
    pos=m.load(W+0x5b0)
    sweep=dict(start=pos,rounds=4096,wraps=0,bytes=0,peak_charge=0,kept_until_unload=0,delayed=0,entries=0)
    for i in range(sweep['rounds']):
        stats=retire(m,pos,i%8==7,i%4!=3,i%9==8,i)
        sweep['entries']+=len(stats['queued'])
        sweep['wraps']+=int(stats['end']<pos)
        sweep['bytes']+=stats['charged']
        sweep['peak_charge']=max(sweep['peak_charge'],stats['charged'])
        sweep['kept_until_unload']+=stats['kept_until_unload']
        sweep['delayed']+=stats['delayed']
        pos=stats['end']
    sweep['end']=pos
    assert sweep['entries']==13369 and sweep['bytes']==868583232
    assert sweep['bytes']==sweep['delayed']+sweep['kept_until_unload']
    assert sweep['wraps']>=1 and (sweep['start']+sweep['entries'])%CAPACITY==pos
    assert start==m.validate(pos)
    note(m)
    functions=set();covered=set()
    for pc,entry in registry().items():
        for span in entry['ranges'].split():
            a,b=(int(x,16) for x in span.split('-'))
            ins={v for v in visited if a<=v<b}
            if ins:functions.add(pc);covered.update(ins)
    assert covered==visited
    assert functions-targets.keys() <= {CALLBACK,NOTIFY}
    assert {symbols[name] for name in ('activateSceneHeap','deactivateSceneHeap','initPartition','allocateImage','releaseImage','flushWindow','unloadScene','retireSlots')}<=functions
    observed={hx(p):targets[p]['stock_sha256'] for p in sorted(functions) if p in targets}
    unknown=[hx(p) for p in sorted(functions) if p not in targets]
    return dict(revision=n,matched=observed,stock_only=unknown,lifted_sha256=sha(engine.source),
                imports=providers,cycles=cases,retirement=matrix,sweep=sweep,hooks=sorted(used),
                scope='Offline lifted US instructions. Synthetic tables and imports. Half of the cycles deliberately relocate volatile memory contrary to the PPSSPP reference. No emulator or hardware result, leak or heap budget inferred.')

if __name__=='__main__':
    n=int(sys.argv[1])
    data=replay(n)
    path=ROOT_FAMILY/f'scene-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['matched']),'whole matches',data['stock_only'],'stock only',len(data['hooks']),'external hooks')
    print(len(data['cycles']),'heap cycles',len(data['retirement']),'retirement cases',data['sweep'])
