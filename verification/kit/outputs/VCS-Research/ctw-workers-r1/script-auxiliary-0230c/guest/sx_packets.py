import importlib.util,sys
from pathlib import Path
import sx_inputs as proof
import sx_rows as oracle
from sx_inputs import BASE,BASES,HERE,ROOT,SUPPORT,SYMBOLS,canonical,checked,hx,sha,word,inputs
from sx_rows import CHALLENGES,ENTRY,LENGTH,PARAM,TRACE,SCRIPT,THUNK,SP,FLOATS,ID,WIDTH

HARNESS='b815d1964ee311744b3bb121483c4f7ff1bcaab53639d678d40948ef7a70d5ac'
RUNTIME='607c909e19130801fa42ba3445ea3c7b16cd553ddf33f10749809ed4081a6711'
BENCH='b05558960e6a2024eb71bae10c6207f4cb8b53c0a0322f281d4510bd76cadbcb'
ASSETS='4b8af5f4ece7d3598192e7495bac18f624527cbc8c99a27d9f99b2b6de054866'
checked(SUPPORT/'guest.py',HARNESS)
spec=importlib.util.spec_from_file_location('sx_guest',SUPPORT/'guest.py')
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


CONTRACT={'boundaries': {'assignScriptIndex': {'args': ['ptr', 's32', 's32'],
                                      'edits': [0, 8],
                                      'id': 1582977051,
                                      'pc': '0880748c',
                                      'reply': 'opaque'},
                'assignScriptPair': {'args': ['ptr', 's32'],
                                     'edits': [0, 8],
                                     'id': 1582977046,
                                     'pc': '088073cc',
                                     'reply': 'opaque'},
                'assignScriptRaw': {'args': ['ptr', 's32'],
                                    'edits': [0, 8],
                                    'id': 1582977038,
                                    'pc': '08807414',
                                    'reply': 'opaque'},
                'callScript': {'args': ['ptr', 's32', 's32'],
                               'edits': [0, 8],
                               'id': 1582977044,
                               'pc': '08807644',
                               'reply': 'opaque'},
                'compareLabelKey': {'args': ['opaque', 'opaque'],
                                    'edits': [0, 8],
                                    'id': 1582977027,
                                    'pc': '08b582cc',
                                    'reply': 'opaque'},
                'copyScriptValue': {'args': ['ptr', 's32'],
                                    'edits': [0, 8],
                                    'id': 1582977037,
                                    'pc': '0880682c',
                                    'reply': 'opaque'},
                'describeCall': {'args': ['ptr', 'opaque', 'ptr'],
                                 'edits': [0, 8],
                                 'id': 1582977026,
                                 'pc': '089e6f54',
                                 'reply': 'opaque'},
                'errorNumber': {'args': [],
                                'edits': [0, 8],
                                'id': 1582977055,
                                'pc': '08b552f4',
                                'reply': 'ptr'},
                'errorText': {'args': ['s32'],
                              'edits': [0, 8],
                              'id': 1582977056,
                              'pc': '08b583a8',
                              'reply': 'opaque'},
                'findCallInfo': {'args': ['ptr', 's32', 'ptr'],
                                 'edits': [0, 8],
                                 'id': 1582977025,
                                 'pc': '089e69e8',
                                 'reply': 'opaque'},
                'insertScriptValue': {'args': ['ptr', 's32'],
                                      'edits': [0, 8],
                                      'id': 1582977047,
                                      'pc': '0880673c',
                                      'reply': 'opaque'},
                'joinScriptValues': {'args': ['ptr', 's32'],
                                     'edits': [0, 8],
                                     'id': 1582977054,
                                     'pc': '08807904',
                                     'reply': 'opaque'},
                'loadScript': {'args': ['ptr', 'opaque', 'ptr', 'opaque'],
                               'edits': [0, 8],
                               'id': 1582977057,
                               'pc': '0880771c',
                               'reply': 'opaque'},
                'loadScriptFile': {'args': ['ptr', 'opaque'],
                                   'edits': [0, 8],
                                   'id': 1582977059,
                                   'pc': '0889e124',
                                   'reply': 'opaque'},
                'popScriptInteger': {'args': ['ptr', 's32'],
                                     'edits': [0, 8],
                                     'id': 1582977052,
                                     'pc': '0889d964',
                                     'reply': 'opaque'},
                'pushScriptCallback': {'args': ['ptr', 'opaque', 's32'],
                                       'edits': [0, 8],
                                       'id': 1582977048,
                                       'pc': '08806fa8',
                                       'reply': 'opaque'},
                'pushScriptFormat': {'args': ['ptr', 'opaque', 'opaque', 'opaque'],
                                     'edits': [0, 8],
                                     'id': 1582977031,
                                     'pc': '08806f24',
                                     'reply': 'opaque'},
                'pushScriptKey': {'args': ['ptr', 'opaque', 'u32'],
                                  'edits': [0, 8],
                                  'id': 1582977032,
                                  'pc': '08806de0',
                                  'reply': 'opaque'},
                'pushScriptMetatable': {'args': ['ptr', 's32'],
                                        'edits': [0, 8],
                                        'id': 1582977039,
                                        'pc': '08807294',
                                        'reply': 'opaque'},
                'pushScriptName': {'args': ['ptr', 'opaque'],
                                   'edits': [0, 8],
                                   'id': 1582977033,
                                   'pc': '08806e68',
                                   'reply': 'opaque'},
                'pushScriptTable': {'args': ['ptr'],
                                    'edits': [0, 8],
                                    'id': 1582977036,
                                    'pc': '08807220',
                                    'reply': 'opaque'},
                'readScriptIndex': {'args': ['ptr', 's32', 's32'],
                                    'edits': [0, 8],
                                    'id': 1582977049,
                                    'pc': '088071ac',
                                    'reply': 'opaque'},
                'readScriptPair': {'args': ['ptr', 's32'],
                                   'edits': [0, 8],
                                   'id': 1582977045,
                                   'pc': '088070dc',
                                   'reply': 'opaque'},
                'readScriptRaw': {'args': ['ptr', 's32'],
                                  'edits': [0, 8],
                                  'id': 1582977034,
                                  'pc': '08807148',
                                  'reply': 'opaque'},
                'removeScriptValue': {'args': ['ptr', 's32'],
                                      'edits': [0, 8],
                                      'id': 1582977042,
                                      'pc': '088066c0',
                                      'reply': 'opaque'},
                'runLoadedScript': {'args': ['ptr', 's32'],
                                    'edits': [0, 8],
                                    'id': 1582977060,
                                    'pc': '0889e47c',
                                    'reply': 'opaque'},
                'scriptArgumentCount': {'args': ['ptr'],
                                        'edits': [0, 8],
                                        'id': 1582977043,
                                        'pc': '08806634',
                                        'reply': 'opaque'},
                'scriptFormatError': {'args': ['ptr', 'opaque', 'opaque', 'opaque', 'opaque'],
                                      'edits': [0, 8],
                                      'id': 1582977028,
                                      'pc': '0889d1fc',
                                      'reply': 'opaque'},
                'scriptSetTop': {'args': ['ptr', 's32'],
                                 'edits': [0, 8],
                                 'id': 1582977035,
                                 'pc': '08806654',
                                 'reply': 'opaque'},
                'scriptTextLength': {'args': ['ptr', 's32'],
                                     'edits': [0, 8],
                                     'id': 1582977053,
                                     'pc': '08806bd8',
                                     'reply': 'opaque'},
                'scriptToText': {'args': ['ptr', 's32'],
                                 'edits': [0, 8],
                                 'id': 1582977040,
                                 'pc': '08806b2c',
                                 'reply': 'opaque'},
                'scriptTypeAt': {'args': ['ptr', 's32'],
                                 'edits': [0, 8],
                                 'id': 1582977029,
                                 'pc': '08806888',
                                 'reply': 'opaque'},
                'scriptTypeName': {'args': ['ptr', 's32'],
                                   'edits': [0, 8],
                                   'id': 1582977030,
                                   'pc': '088068b4',
                                   'reply': 'opaque'},
                'scriptUserData': {'args': ['ptr', 's32'],
                                   'edits': [0, 8],
                                   'id': 1582977041,
                                   'pc': '08806c5c',
                                   'reply': 'opaque'},
                'setScriptMetatable': {'args': ['ptr', 's32'],
                                       'edits': [0, 8],
                                       'id': 1582977050,
                                       'pc': '08807510',
                                       'reply': 'opaque'},
                'stringBytes': {'args': ['opaque'],
                                'edits': [0, 8],
                                'id': 1582977061,
                                'pc': '08b58974',
                                'reply': 'opaque'},
                'writeFormat': {'args': ['ptr', 'opaque', 'opaque'],
                                'edits': [0, 8],
                                'id': 1582977058,
                                'pc': '08b55920',
                                'reply': 'opaque'}},
 'callbacks': 0,
 'capacity': 32,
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
 'group': 'script-auxiliary-0230c',
 'proof': 'e0af14dd9d2d7204f5160d06631dddcf86a0c5e05c7e8cd90fe006cd6464583d',
 'roots': {'appendBufferText': {'args': ['ptr', 'opaque', 'u32'],
                                'depth': 80,
                                'guards': [[0, 128], [11008, 11264]],
                                'pc': '0889de24',
                                'return': 'void',
                                'rows': 7},
           'appendTopText': {'args': ['ptr'],
                             'depth': 64,
                             'guards': [[0, 128], [11008, 11264]],
                             'pc': '0889def0',
                             'return': 'void',
                             'rows': 18},
           'balanceTextPieces': {'args': ['ptr'],
                                 'depth': 32,
                                 'guards': [[0, 128], [11008, 11264]],
                                 'pc': '0889dd14',
                                 'return': 'void',
                                 'rows': 15},
           'callMetatableField': {'args': ['ptr', 's32', 'opaque'],
                                  'depth': 32,
                                  'guards': [[0, 128], [11008, 11264]],
                                  'pc': '0889d76c',
                                  'return': 's32',
                                  'rows': 11},
           'checkNamedData': {'args': ['ptr', 's32', 'opaque'],
                              'depth': 16,
                              'guards': [[0, 128], [11008, 11264]],
                              'pc': '0889d374',
                              'return': 'opaque',
                              'rows': 5},
           'createNamedMetatable': {'args': ['ptr', 'opaque'],
                                    'depth': 16,
                                    'guards': [[0, 128], [11008, 11264]],
                                    'pc': '0889d28c',
                                    'return': 's32',
                                    'rows': 3},
           'elementCount': {'args': ['ptr', 's32'],
                            'depth': 32,
                            'guards': [[0, 128], [11008, 11264]],
                            'pc': '0889db90',
                            'return': 's32',
                            'rows': 8},
           'emptyTextBuffer': {'args': ['ptr'],
                               'depth': 16,
                               'guards': [[0, 128], [11008, 11264]],
                               'pc': '0889dcac',
                               'return': 's32',
                               'rows': 4},
           'finishTextBuffer': {'args': ['ptr'],
                                'depth': 32,
                                'guards': [[0, 128], [11008, 11264]],
                                'pc': '0889deb8',
                                'return': 'void',
                                'rows': 4},
           'loadScriptText': {'args': ['ptr', 'opaque', 'u32', 'opaque'],
                              'depth': 16,
                              'guards': [[0, 128], [11008, 11264]],
                              'pc': '0889e390',
                              'return': 's32',
                              'rows': 2},
           'prepareTextBuffer': {'args': ['ptr'],
                                 'depth': 48,
                                 'guards': [[0, 128], [11008, 11264]],
                                 'pc': '0889ddec',
                                 'return': 'ptr',
                                 'rows': 3},
           'pushCountTable': {'args': ['ptr'],
                              'depth': 16,
                              'guards': [[0, 128], [11008, 11264]],
                              'pc': '0889d9d8',
                              'return': 'void',
                              'rows': 3},
           'pushMetatableField': {'args': ['ptr', 's32', 'opaque'],
                                  'depth': 16,
                                  'guards': [[0, 128], [11008, 11264]],
                                  'pc': '0889d6dc',
                                  'return': 's32',
                                  'rows': 4},
           'pushNamedMetatable': {'args': ['ptr', 'opaque'],
                                  'depth': 16,
                                  'guards': [[0, 128], [11008, 11264]],
                                  'pc': '0889d344',
                                  'return': 'void',
                                  'rows': 2},
           'pushScriptPosition': {'args': ['ptr', 's32'],
                                  'depth': 112,
                                  'guards': [[0, 128], [11008, 11264]],
                                  'pc': '0889d184',
                                  'return': 'void',
                                  'rows': 5},
           'registerScriptLibrary': {'args': ['ptr', 'opaque', 'ptr', 's32'],
                                     'depth': 32,
                                     'guards': [[0, 128], [11008, 11264]],
                                     'pc': '0889d80c',
                                     'return': 'void',
                                     'rows': 7},
           'reportReadFailure': {'args': ['ptr', 's32'],
                                 'depth': 32,
                                 'guards': [[0, 128], [11008, 11264]],
                                 'pc': '0889e0a8',
                                 'return': 's32',
                                 'rows': 2},
           'reportScriptFailure': {'args': ['ptr', 's32'],
                                   'depth': 16,
                                   'guards': [[0, 128], [11008, 11264]],
                                   'pc': '0889e3bc',
                                   'return': 'void',
                                   'rows': 5},
           'runScriptChunk': {'args': ['ptr', 'opaque', 'u32', 'opaque'],
                              'depth': 32,
                              'guards': [[0, 128], [11008, 11264]],
                              'pc': '0889e504',
                              'return': 's32',
                              'rows': 2},
           'runScriptFile': {'args': ['ptr', 'opaque'],
                             'depth': 16,
                             'guards': [[0, 128], [11008, 11264]],
                             'pc': '0889e4d4',
                             'return': 's32',
                             'rows': 3},
           'runScriptText': {'args': ['ptr', 'opaque'],
                             'depth': 48,
                             'guards': [[0, 128], [11008, 11264]],
                             'pc': '0889e534',
                             'return': 's32',
                             'rows': 3},
           'scriptArgumentError': {'args': ['ptr', 's32', 'opaque'],
                                   'depth': 112,
                                   'guards': [[0, 128], [11008, 11264]],
                                   'pc': '0889cffc',
                                   'return': 's32',
                                   'rows': 10},
           'scriptExpectedError': {'args': ['ptr', 's32', 'opaque'],
                                   'depth': 144,
                                   'guards': [[0, 128], [11008, 11264]],
                                   'pc': '0889d0c4',
                                   'return': 's32',
                                   'rows': 3},
           'scriptTypeError': {'args': ['ptr', 's32', 's32'],
                               'depth': 160,
                               'guards': [[0, 128], [11008, 11264]],
                               'pc': '0889d140',
                               'return': 'void',
                               'rows': 3},
           'setElementCount': {'args': ['ptr', 's32', 's32'],
                               'depth': 48,
                               'guards': [[0, 128], [11008, 11264]],
                               'pc': '0889da8c',
                               'return': 'void',
                               'rows': 7}},
 'slot': 11264,
 'stack': 11008,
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
        controls='Accepted interpreter state and callback table definitions of checkpoint 0230.')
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
