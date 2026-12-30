import importlib.util,sys
from pathlib import Path
import pt_inputs as proof
import pt_rows as oracle
from pt_inputs import BASE,BASES,HERE,ROOT,SUPPORT,SYMBOLS,canonical,checked,hx,sha,word,inputs
from pt_rows import CHALLENGES,ENTRY,LENGTH,PARAM,TRACE,SCRIPT,THUNK,SP,FLOATS,ID,WIDTH

HARNESS='b815d1964ee311744b3bb121483c4f7ff1bcaab53639d678d40948ef7a70d5ac'
RUNTIME='607c909e19130801fa42ba3445ea3c7b16cd553ddf33f10749809ed4081a6711'
BENCH='b05558960e6a2024eb71bae10c6207f4cb8b53c0a0322f281d4510bd76cadbcb'
ASSETS='4b8af5f4ece7d3598192e7495bac18f624527cbc8c99a27d9f99b2b6de054866'
checked(SUPPORT/'guest.py',HARNESS)
spec=importlib.util.spec_from_file_location('pt_guest',SUPPORT/'guest.py')
g=importlib.util.module_from_spec(spec)
prior={k:sys.modules.get(k)for k in ('identity','observations')}
try:
    sys.modules.update(identity=proof,observations=oracle)
    spec.loader.exec_module(g)
finally:
    for k,v in prior.items():
        if v is None:sys.modules.pop(k,None)
        else:sys.modules[k]=v
g.TARGETS={**proof.TARGETS,**proof.DEPEND}


CONTRACT={'boundaries': {'checkChild_08a1a2ec': {'args': ['ptr'],
                                        'edits': [0, 1],
                                        'id': 1587154951,
                                        'pc': '08a1a2ec',
                                        'reply': 's32'},
                'findEntry_08861bfc': {'args': ['ptr', 's32'],
                                       'edits': [0, 1],
                                       'id': 1587154947,
                                       'pc': '08861bfc',
                                       'reply': 'nullable'},
                'guardActive_08aabb88': {'args': [],
                                         'edits': [0, 1],
                                         'id': 1587154949,
                                         'pc': '08aabb88',
                                         'reply': 's32'},
                'next_08b24720': {'args': ['ptr'],
                                  'edits': [0, 1],
                                  'id': 1587154953,
                                  'pc': '08b24720',
                                  'reply': 'nullable'},
                'prepareFields_0887d228': {'args': ['ptr', 'ptr', 'ptr'],
                                           'edits': [0, 1],
                                           'id': 1587154948,
                                           'pc': '0887d228',
                                           'reply': 'opaque'},
                'prev_08b246f0': {'args': ['ptr'],
                                  'edits': [0, 1],
                                  'id': 1587154954,
                                  'pc': '08b246f0',
                                  'reply': 'nullable'},
                'readCondition_08b0d940': {'args': ['ptr', 's32'],
                                           'edits': [0, 1],
                                           'id': 1587154945,
                                           'pc': '08b0d940',
                                           'reply': 's32'},
                'releaseGuard_08aabaf4': {'args': ['u32'],
                                          'edits': [0, 1],
                                          'id': 1587154950,
                                          'pc': '08aabaf4',
                                          'reply': 'opaque'},
                'releaseItem': {'args': ['ptr'],
                                'edits': [0, 1],
                                'id': 1587154957,
                                'pc': '08a40c70',
                                'reply': 'opaque'},
                'selectItem_08907f9c': {'args': ['ptr', 's32'],
                                        'edits': [0, 1],
                                        'id': 1587154956,
                                        'pc': '08907f9c',
                                        'reply': 'opaque'},
                'setPair_0890816c': {'args': ['ptr', 's32'],
                                     'edits': [0, 1],
                                     'id': 1587154958,
                                     'pc': '0890816c',
                                     'reply': 'opaque'},
                'setState_0890f28c': {'args': ['ptr', 's32'],
                                      'edits': [0, 1],
                                      'id': 1587154955,
                                      'pc': '0890f28c',
                                      'reply': 'opaque'},
                'stateReady_08906de4': {'args': ['ptr'],
                                        'edits': [0, 1],
                                        'id': 1587154952,
                                        'pc': '08906de4',
                                        'reply': 's32'},
                'writeCondition_08b0d904': {'args': ['ptr', 's32', 's32'],
                                            'edits': [0, 1],
                                            'id': 1587154946,
                                            'pc': '08b0d904',
                                            'reply': 'opaque'}},
 'callbacks': 0,
 'capacity': 12,
 'faults': ['answer',
            'saved',
            'sp',
            'gp',
            'resume',
            'first',
            'middle',
            'last',
            'frame',
            'seen',
            'cursor',
            'script',
            'float',
            'stack',
            'guard',
            'effect'],
 'group': 'state-calls-0232a',
 'proof': 'f4afca300239fdd06fb8a7baf5834a3450c3d0f61cd0e509b8f7085aedae8d5f',
 'roots': {'addEntry_08861c90': {'args': ['ptr', 's32', 'u8', 's32'],
                                 'depth': 16,
                                 'guards': [[0, 128], [8192, 8448]],
                                 'pc': '08861c90',
                                 'return': 'void',
                                 'rows': 5},
           'checkChildren_0889e57c': {'args': ['ptr'],
                                      'depth': 16,
                                      'guards': [[0, 128], [8192, 8448]],
                                      'pc': '0889e57c',
                                      'return': 's32',
                                      'rows': 4},
           'checkState_088e4548': {'args': ['ptr'],
                                   'depth': 16,
                                   'guards': [[0, 128], [8192, 8448]],
                                   'pc': '088e4548',
                                   'return': 's32',
                                   'rows': 10},
           'clearGuard_08887e54': {'args': ['bytes'],
                                   'depth': 16,
                                   'guards': [[0, 128], [8192, 8448]],
                                   'pc': '08887e54',
                                   'return': 'void',
                                   'rows': 4},
           'clearItems_0890849c': {'args': ['ptr'],
                                   'depth': 16,
                                   'guards': [[0, 128], [8192, 8448]],
                                   'pc': '0890849c',
                                   'return': 'void',
                                   'rows': 2},
           'prepareOnce_0887d108': {'args': ['ptr'],
                                    'depth': 16,
                                    'guards': [[0, 128], [8192, 8448]],
                                    'pc': '0887d108',
                                    'return': 'void',
                                    'rows': 6},
           'resetCondition_08832f40': {'args': ['ptr'],
                                       'depth': 16,
                                       'guards': [[0, 128], [8192, 8448]],
                                       'pc': '08832f40',
                                       'return': 'void',
                                       'rows': 5},
           'resetState_0890562c': {'args': ['ptr', 'ptr'],
                                   'depth': 16,
                                   'guards': [[0, 128], [8192, 8448]],
                                   'pc': '0890562c',
                                   'return': 'void',
                                   'rows': 5},
           'unlinkPair_08904a3c': {'args': ['ptr', 'ptr'],
                                   'depth': 16,
                                   'guards': [[0, 128], [8192, 8448]],
                                   'pc': '08904a3c',
                                   'return': 'void',
                                   'rows': 5}},
 'slot': 8448,
 'stack': 8192,
 'traps': {}}

from collections import Counter
import struct

assert BASES==(0x08804000,0x0880c000) and BASE==BASES[0]
assert proof.PROOF==CONTRACT['proof'] and proof.STAGE.name==CONTRACT['group']
assert {k:hx(v)for k,v in proof.TARGETS.items()}=={k:r['pc']for k,r in CONTRACT['roots'].items()}
assert set(proof.DEPEND)==set(proof.P['helpers'])
assert oracle.REGISTERS==(31,29,28,30,*range(16,24))
assert tuple(oracle.FPRS)==(12,13,*range(20,32))
assert LENGTH==CONTRACT['slot'] and SP==CONTRACT['stack']
assert list(CHALLENGES)==['ok',*CONTRACT['faults']] and not oracle.COPY
SERVICE=CONTRACT['boundaries']
assert WIDTH=={k:len(v['args'])for k,v in SERVICE.items()}
assert ID=={k:v['id']for k,v in SERVICE.items()}
assert all(SYMBOLS[k]==int(v['pc'],16)for k,v in SERVICE.items())
assert set(SERVICE).isdisjoint(g.TARGETS)
TRAPS=[int(v,16)for v in CONTRACT['traps'].values()]
if CONTRACT['callbacks']:
    assert len(proof.ROUTINES)==CONTRACT['callbacks']
    TRAPS.extend(proof.ROUTINES)
assert len(TRAPS)==len(set(TRAPS)) and all(not x%4 for x in TRAPS)
assert set(TRAPS).isdisjoint(SYMBOLS[k]for k in (*g.TARGETS,*WIDTH))


def layout(r,abi):
    n=len(r.globals)*4
    cap=CONTRACT['capacity']
    regions=[(oracle.CURSOR,8),(oracle.RESULT,56),(FLOATS,56),(oracle.FOUT,48),
             (oracle.GLOBAL_IN,n),(oracle.GLOBAL_OUT,n),(TRACE,64*cap),(SCRIPT,128*cap)]
    spans=sorted((a,a+b)for a,b in regions if b)
    assert all(0<=a<b<=SP-abi['depth'] and not a%4 for a,b in spans)
    assert all(b<=c for (a,b),(c,d) in zip(spans,spans[1:]))
    assert len(r.globals)==len(set(r.globals)) and len(r.globals)*20+8<4096
    assert len(r.events)<=cap
    assert len(r.original)==len(r.expected)==LENGTH
    assert r.sp==r.slot+SP and not r.sp%16 and r.reg[29]==r.sp
    assert r.reg[28]==proof.GP+r.shift and r.reg[31]==r.link
    assert set(r.reg)=={*range(4,12),*oracle.REGISTERS}
    assert [word(r.original,FLOATS+4*i)for i in range(14)]==[r.freg[j] for j in oracle.FPRS]
    return spans


def argument(r,spans,t,x):
    assert type(x)is int and 0<=x<=0xffffffff,(r.index,t,x)
    if t in ('u8','u16'):assert x<1<<int(t[1:])
    elif t in ('s8','s16'):
        high=1<<(int(t[1:])-1)
        assert x<high or x>=0x100000000-high
    elif t in ('ptr','wide','bytes','nullable'):
        if not x and t=='nullable':return
        width={'bytes':1,'wide':2}.get(t,4)
        assert x and not x%width
        off=x-r.slot
        if 0<=off<=LENGTH-width:
            assert not any(a<off+width and off<b for a,b in spans)
        else:assert (x&~3) in r.globals,(t,hx(x))
    else:assert t in ('s32','u32','masked16','opaque')


def call_site(inst,r,name,ra,sp,gp):
    assert gp==r.reg[28] and sp%16==0
    assert r.sp-CONTRACT['roots'][r.name]['depth']<=sp<=r.sp
    target=SYMBOLS[name]+inst.shift
    for caller,body in inst.linked.items():
        off=ra-8-g.TARGETS[caller]-inst.shift
        if 0<=off<=len(body)-8:
            assert not off%4 and word(body,off)==(3<<26)|(target>>2),(caller,name,hx(ra))
            return
    raise AssertionError(('unbacked call site',name,hx(ra)))


def validate_positive(inst,r):
    abi=CONTRACT['roots'][r.name]
    spans=layout(r,abi)
    for k,t in enumerate(abi['args']):argument(r,spans,t,r.reg[4+k])
    assert not r.negative and not r.xor
    regs=oracle.REGISTERS
    # Reconstruct the entire positive slot independently from the declared
    # ordered stores, pre-call observations, global snapshot and actual ABI.
    e=bytearray(r.original)
    glob={p:bytearray(e[oracle.GLOBAL_IN+4*j:oracle.GLOBAL_IN+4*j+4])for j,p in enumerate(r.globals)}
    def emit(off,*vals):
        struct.pack_into('<'+'I'*len(vals),e,off,*vals)
    mode=abi['return']
    if mode=='f0':
        assert r.result is None
        emit(oracle.RESULT+4,r.f0)
    else:
        assert r.f0 is None
        if mode=='void':assert r.result is None
        else:
            argument(r,spans,'u32' if mode=='incidental' else mode,r.result)
            emit(oracle.RESULT,r.result)
    emit(oracle.RESULT+8,*(r.resume if k==31 else r.reg[k]for k in regs))
    emit(oracle.FOUT,*(r.freg[k]for k in oracle.FPRS[2:]))
    emit(oracle.CURSOR,r.slot+TRACE+64*len(r.events),r.slot+SCRIPT+128*len(r.events))
    for addr,width,val in r.writes:
        assert width in (1,2,4) and not addr%width
        raw=val.to_bytes(width,'little')
        if (addr&~3) in glob:
            glob[addr&~3][addr%4:addr%4+width]=raw
        else:
            off=addr-r.slot
            assert 0<=off<=SP-width
            assert all(off+width<=a or off>=b for a,b in spans+abi['guards'])
            e[off:off+width]=raw
    for j,p in enumerate(r.globals):
        emit(oracle.GLOBAL_OUT+4*j,word(glob[p],0))
    for name,ra,sp,gp,*_ in r.direct:
        assert name in proof.DEPEND
        call_site(inst,r,name,ra,sp,gp)
    for i,(name,record,seen,edits,reply)in enumerate(r.events):
        data=SERVICE[name]
        assert len(record)==4+WIDTH[name] and record[0]==ID[name]
        call_site(inst,r,name,*record[1:4])
        for t,x in zip(data['args'],record[4:],strict=True):argument(r,spans,t,x)
        argument(r,spans,data['reply'],reply)
        assert len(seen)==4 and data['edits'][0]<=len(edits)<=data['edits'][1]
        for addr,val in [*seen,*edits]:
            argument(r,spans,'ptr',addr)
            argument(r,spans,'u32',val)
        # Scripted post-call writes have to be represented in the ordered
        # writes already checked by the independent lifted replay.
        for addr,val in edits:assert [addr,4,val] in r.writes
        script=[reply,*[a for a,v in seen],*[x for edit in edits for x in edit]]
        script+=[0]*(32-len(script))
        assert list(struct.unpack_from('<32I',r.original,SCRIPT+i*128))==script
        emit(TRACE+i*64,*record)
        emit(TRACE+i*64+48,*(v for a,v in seen))
    assert e==r.expected,(r.index,'unexpected slot mutation')
    assert all(e[a:b]==r.original[a:b]for a,b in abi['guards'])
    assert len({r.wrong(k)for k in CHALLENGES[1:]})==16
    for k in CHALLENGES[1:]:
        pos,mask=r.wrong(k)
        assert type(pos)is int and 0<=pos<=LENGTH-4 and not pos%4
        assert type(mask)is int and 0<mask<=0xffffffff


class Fixture(g.Guest):
    def __init__(self,base,linked,kind,signature):
        super().__init__(base,linked,kind)
        self.tag=sha((signature+kind+self.tag).encode())[:14]

    def boot(self):
        super().boot()
        for pc in TRAPS:self.put(pc+self.shift,g.u(13),'trap_'+hx(pc))

    def main(self):
        super().main()
        for row in self.rows:
            c=g.Code(row.pc)
            for i,reg in enumerate(oracle.FPRS):
                off=FLOATS+4*i-SP
                assert -32768<=off<32768
                c.emit((49<<26)|(29<<21)|(reg<<16)|(off&65535))
            c.jump(row.root,True)
            assert c.pc==row.link
            for i,reg in enumerate(oracle.FPRS[2:]):
                off=oracle.FOUT+4*i-SP
                assert -32768<=off<32768
                c.emit((57<<26)|(29<<21)|(reg<<16)|(off&65535))
            c.li(31,row.resume)
            c.emit(0x03e00008,0)
            row.wrapper=c.done()
            assert len(row.wrapper)==0x80
            self.put(c.address,row.wrapper,'frame_'+str(row.index))

def validate(inst,packet,positive):
    assert len(inst.observed)==len(inst.rows)==oracle.ROWS
    assert word(packet,24)==ENTRY and packet.count(inst.expected.encode()+b'\n')==1
    def read_at(addr,n):
        off=0x1000+addr-g.LOAD
        assert 0x1000<=off<=len(packet)-n
        return packet[off:off+n]
    for name,addr in g.TARGETS.items():
        assert read_at(addr+inst.shift,len(inst.linked[name]))==inst.linked[name]
    assert Counter(r.name for r in inst.rows)=={k:d['rows']for k,d in CONTRACT['roots'].items()}
    assert set(inst.linked)==set(g.TARGETS)
    assert {t[0]for r in inst.rows for t in r.direct}==set(proof.DEPEND)
    assert {t[0]for r in inst.rows for t in r.events}==set(SERVICE)
    for pc in TRAPS:assert read_at(pc+inst.shift,4)==g.u(13)
    for i,name in enumerate(WIDTH):
        bridge=read_at(SYMBOLS[name]+inst.shift,8)
        assert word(bridge,0)==(2<<26)|((THUNK+i*0x400)>>2) and not word(bridge,4)
    for addr in inst.rows[0].globals:
        assert read_at(addr,4)==bytes(4)
    for r in inst.rows:
        assert r.root==proof.TARGETS[r.name]+inst.shift
        assert read_at(r.pc,len(r.wrapper))==r.wrapper
        assert word(r.wrapper,56)==(3<<26)|(r.root>>2) and not word(r.wrapper,60)
        assert r.link==r.pc+64 and word(r.wrapper,len(r.wrapper)-8)==0x03e00008
        assert read_at(r.slot,LENGTH)==r.original and read_at(r.slot+LENGTH,LENGTH)==r.expected
        if positive is None:
            validate_positive(inst,r)
            assert inst.observed[r.index]['events']==r.events
        else:
            old=positive.rows[r.index]
            assert inst.linked==positive.linked and old.reg==r.reg and old.original==r.original and old.events==r.events
            pos,mask=old.wrong(inst.challenge)
            assert r.negative==r.slot+pos and r.xor==mask and mask and not pos%4
            assert r.expected[:pos]==old.expected[:pos] and r.expected[pos+4:]==old.expected[pos+4:]
            assert word(r.expected,pos)^word(old.expected,pos)==mask

def packets(**kwargs):
    checked(ROOT/'work/vcs/headless/bench.py',BENCH)
    images,origin=inputs(**kwargs)
    signature=sha(canonical(origin))
    payload,tests,observed={},{},{}
    for base in BASES:
        control=None
        for kind in CHALLENGES:
            inst=Fixture(base,images[base],kind,signature)
            packet=inst.elf()
            validate(inst,packet,control)
            if kind=='ok':
                control=inst
                observed[hx(base)]=[dict(**obs,lifted=oracle.replay(row))
                                    for row,obs in zip(inst.rows,inst.observed,strict=True)]
            key='family-'+kind+'_'+hx(base)
            if base==BASE:key={'ok':'smoke','answer':'negative'}.get(kind,key)
            assert key not in payload
            payload[key]=packet
            changes=[[r.index,hx(r.negative),hx(r.xor)] for r in inst.rows if r.negative]
            assert len(changes)==(0 if kind=='ok' else oracle.ROWS)
            tests[key]=dict(sha256=sha(packet),base=hx(base),kind=kind,loops=1,
                            expected=inst.expected,expected_rejections=len(changes),changes=changes)
    assert len(tests)==len({t['sha256'] for t in tests.values()})==2*len(CHALLENGES)==34
    for base in BASES:
        group=[t for t in tests.values() if t['base']==hx(base) and t['kind']!='ok']
        assert len(group)==len(CHALLENGES)-1
        for i in range(oracle.ROWS):
            assert all(t['changes'][i][0]==i for t in group)
            assert len({tuple(t['changes'][i][1:]) for t in group})==len(group)
    assert {len(image)for image in payload.values()}=={7327944}
    manifest=dict(provenance=origin,clean_credit=0,cpu_mhz=333,runtime=RUNTIME,runner=BENCH,
        harness=HARNESS,generator={p.name:sha(p.read_bytes())for p in sorted(HERE.glob('*.py'))},
        rows=observed,tests=tests,independent_effects_sha256=sha(canonical(observed)),
        positive_rows_per_base=oracle.ROWS,targets={hx(pc):n for n,pc in proof.TARGETS.items()},
        direct_dependencies=sorted(proof.DEPEND),modeled=sorted(ID),
        controls='Observe handler arguments, live fields, order, immediate return values, signed limits, masks, and adjacent bytes. The -1 condition is a stress case.')
    assert sum(map(len,payload.values()))+len(canonical(manifest))<256*1024*1024
    return payload,manifest

def store(folder,payload,manifest):
    assert folder.parent.resolve()==HERE and not folder.exists() and not folder.is_symlink()
    folder.mkdir()
    cases=folder/'cases'
    cases.mkdir()
    for label,body in payload.items():
        path=cases/(label+'.elf')
        with path.open('xb') as f:f.write(body)
        checked(path,manifest['tests'][label]['sha256'])
    with (cases/'cases.json').open('xb') as f:f.write(canonical(manifest))
