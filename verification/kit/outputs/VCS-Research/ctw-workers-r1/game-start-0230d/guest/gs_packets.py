import importlib.util,sys
from pathlib import Path
import gs_inputs as proof
import gs_rows as oracle
from gs_inputs import BASE,BASES,HERE,ROOT,SUPPORT,SYMBOLS,canonical,checked,hx,sha,word,inputs
from gs_rows import CHALLENGES,ENTRY,LENGTH,PARAM,TRACE,SCRIPT,THUNK,SP,FLOATS,ID,WIDTH

HARNESS='b815d1964ee311744b3bb121483c4f7ff1bcaab53639d678d40948ef7a70d5ac'
RUNTIME='607c909e19130801fa42ba3445ea3c7b16cd553ddf33f10749809ed4081a6711'
BENCH='b05558960e6a2024eb71bae10c6207f4cb8b53c0a0322f281d4510bd76cadbcb'
ASSETS='4b8af5f4ece7d3598192e7495bac18f624527cbc8c99a27d9f99b2b6de054866'
checked(SUPPORT/'guest.py',HARNESS)
spec=importlib.util.spec_from_file_location('gs_guest',SUPPORT/'guest.py')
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


CONTRACT={'boundaries': {'attachCamera': {'args': ['opaque', 'ptr'],
                                 'edits': [0, 8],
                                 'id': 1582972991,
                                 'pc': '08a1d178',
                                 'reply': 'opaque'},
                'chooseSplash': {'args': [],
                                 'edits': [0, 8],
                                 'id': 1582972990,
                                 'pc': '089353a0',
                                 'reply': 'ptr'},
                'clearByte_08990b60': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972942,
                                       'pc': '08990b60',
                                       'reply': 'opaque'},
                'clearDisplays': {'args': [],
                                  'edits': [0, 8],
                                  'id': 1582972943,
                                  'pc': '08953898',
                                  'reply': 'opaque'},
                'clearEmpireHud': {'args': ['ptr'],
                                   'edits': [0, 8],
                                   'id': 1582972992,
                                   'pc': '0886db9c',
                                   'reply': 'opaque'},
                'clearHalf_08932c94': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972929,
                                       'pc': '08932c94',
                                       'reply': 'opaque'},
                'clearHalf_08990b50': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972930,
                                       'pc': '08990b50',
                                       'reply': 'opaque'},
                'clearHalf_08a35524': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972931,
                                       'pc': '08a35524',
                                       'reply': 'opaque'},
                'clearLoadingProgress': {'args': [],
                                         'edits': [0, 8],
                                         'id': 1582972932,
                                         'pc': '08935484',
                                         'reply': 'opaque'},
                'clearPositionTables': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972933,
                                        'pc': '08a94214',
                                        'reply': 'opaque'},
                'clearRecords_0882766c': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972934,
                                          'pc': '0882766c',
                                          'reply': 'opaque'},
                'clearRecords_0893f9b8': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972935,
                                          'pc': '0893f9b8',
                                          'reply': 'opaque'},
                'clearRecords_0897fe60': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972936,
                                          'pc': '0897fe60',
                                          'reply': 'opaque'},
                'clearRecords_089cf18c': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972937,
                                          'pc': '089cf18c',
                                          'reply': 'opaque'},
                'clearRecords_089edee8': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972938,
                                          'pc': '089edee8',
                                          'reply': 'opaque'},
                'clearRecords_08ab4b00': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972939,
                                          'pc': '08ab4b00',
                                          'reply': 'opaque'},
                'clearSceneInput': {'args': ['ptr', 'u32'],
                                    'edits': [0, 8],
                                    'id': 1582972993,
                                    'pc': '0898ba34',
                                    'reply': 'opaque'},
                'clearStatistics': {'args': [],
                                    'edits': [0, 8],
                                    'id': 1582972940,
                                    'pc': '08991788',
                                    'reply': 'opaque'},
                'clearTimerSlots': {'args': [],
                                    'edits': [0, 8],
                                    'id': 1582972941,
                                    'pc': '088f27e4',
                                    'reply': 'opaque'},
                'collectPlacedObjects': {'args': ['opaque'],
                                         'edits': [0, 8],
                                         'id': 1582972994,
                                         'pc': '089f4f70',
                                         'reply': 'opaque'},
                'controllerForPlayer': {'args': ['u32'],
                                        'edits': [0, 8],
                                        'id': 1582972995,
                                        'pc': '0898b428',
                                        'reply': 'ptr'},
                'copyTextureName': {'args': ['opaque', 'ptr'],
                                    'edits': [0, 8],
                                    'id': 1582972996,
                                    'pc': '08b5831c',
                                    'reply': 'opaque'},
                'createFakePlanes': {'args': [],
                                     'edits': [0, 8],
                                     'id': 1582972944,
                                     'pc': '089fd8a0',
                                     'reply': 'opaque'},
                'createObjectPools': {'args': [],
                                      'edits': [0, 8],
                                      'id': 1582972945,
                                      'pc': '08990190',
                                      'reply': 'opaque'},
                'createRadarService': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972946,
                                       'pc': '08b65844',
                                       'reply': 'opaque'},
                'createService_08b657e8': {'args': [],
                                           'edits': [0, 8],
                                           'id': 1582972947,
                                           'pc': '08b657e8',
                                           'reply': 'opaque'},
                'createService_08b65b0c': {'args': [],
                                           'edits': [0, 8],
                                           'id': 1582972948,
                                           'pc': '08b65b0c',
                                           'reply': 'opaque'},
                'createService_08b671d4': {'args': [],
                                           'edits': [0, 8],
                                           'id': 1582972949,
                                           'pc': '08b671d4',
                                           'reply': 'opaque'},
                'drainStreaming': {'args': ['u32'],
                                   'edits': [0, 8],
                                   'id': 1582972997,
                                   'pc': '08ad3610',
                                   'reply': 'opaque'},
                'empty_08ab043c': {'args': [],
                                   'edits': [0, 8],
                                   'id': 1582972950,
                                   'pc': '08ab043c',
                                   'reply': 'opaque'},
                'empty_08ad3598': {'args': ['u32'],
                                   'edits': [0, 8],
                                   'id': 1582972998,
                                   'pc': '08ad3598',
                                   'reply': 'opaque'},
                'empty_08ad35a0': {'args': ['u32'],
                                   'edits': [0, 8],
                                   'id': 1582972999,
                                   'pc': '08ad35a0',
                                   'reply': 'opaque'},
                'enterArea': {'args': ['opaque'],
                              'edits': [0, 8],
                              'id': 1582973000,
                              'pc': '08ad3558',
                              'reply': 'opaque'},
                'fillPoints_088b9d3c': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972951,
                                        'pc': '088b9d3c',
                                        'reply': 'opaque'},
                'fillZoneModels': {'args': [],
                                   'edits': [0, 8],
                                   'id': 1582972952,
                                   'pc': '08a87458',
                                   'reply': 'opaque'},
                'findTrafficLights': {'args': [],
                                      'edits': [0, 8],
                                      'id': 1582972953,
                                      'pc': '08b22eb0',
                                      'reply': 'opaque'},
                'forward_0886a6b4': {'args': [],
                                     'edits': [0, 8],
                                     'id': 1582972954,
                                     'pc': '0886a6b4',
                                     'reply': 'opaque'},
                'forward_0897f7fc': {'args': [],
                                     'edits': [0, 8],
                                     'id': 1582972955,
                                     'pc': '0897f7fc',
                                     'reply': 'opaque'},
                'initGameCamera': {'args': ['opaque'],
                                   'edits': [0, 8],
                                   'id': 1582973001,
                                   'pc': '08a22268',
                                   'reply': 'opaque'},
                'initMessages': {'args': [],
                                 'edits': [0, 8],
                                 'id': 1582972956,
                                 'pc': '08ab8970',
                                 'reply': 'opaque'},
                'initReferences': {'args': [],
                                   'edits': [0, 8],
                                   'id': 1582972957,
                                   'pc': '08a92d14',
                                   'reply': 'opaque'},
                'initSkidmarks': {'args': [],
                                  'edits': [0, 8],
                                  'id': 1582972958,
                                  'pc': '08b20004',
                                  'reply': 'opaque'},
                'leaf_089606d0': {'args': ['opaque'],
                                  'edits': [0, 8],
                                  'id': 1582973002,
                                  'pc': '089606d0',
                                  'reply': 'opaque'},
                'loadCloudTextures': {'args': [],
                                      'edits': [0, 8],
                                      'id': 1582972959,
                                      'pc': '0888ccd4',
                                      'reply': 'opaque'},
                'loadCoronaTextures': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972960,
                                       'pc': '0898124c',
                                       'reply': 'opaque'},
                'loadLeafTextures': {'args': [],
                                     'edits': [0, 8],
                                     'id': 1582972961,
                                     'pc': '08a906d0',
                                     'reply': 'opaque'},
                'loadMarkerTextures': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972962,
                                       'pc': '08a17928',
                                       'reply': 'opaque'},
                'loadParticleSprites': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972963,
                                        'pc': '088ff808',
                                        'reply': 'opaque'},
                'loadRadarIcons': {'args': ['ptr'],
                                   'edits': [0, 8],
                                   'id': 1582973003,
                                   'pc': '088101b8',
                                   'reply': 'opaque'},
                'loadShadowTextures': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972964,
                                       'pc': '08a96074',
                                       'reply': 'opaque'},
                'prepareScripts': {'args': ['u8'],
                                   'edits': [0, 8],
                                   'id': 1582973004,
                                   'pc': '088690ac',
                                   'reply': 's32'},
                'processCamera': {'args': ['opaque'],
                                  'edits': [0, 8],
                                  'id': 1582973005,
                                  'pc': '08a225a4',
                                  'reply': 'opaque'},
                'processScripts': {'args': [],
                                   'edits': [0, 8],
                                   'id': 1582972965,
                                   'pc': '088697ec',
                                   'reply': 'opaque'},
                'registerModels_0895ca94': {'args': [],
                                            'edits': [0, 8],
                                            'id': 1582972966,
                                            'pc': '0895ca94',
                                            'reply': 'opaque'},
                'registerModels_0896fd74': {'args': [],
                                            'edits': [0, 8],
                                            'id': 1582972967,
                                            'pc': '0896fd74',
                                            'reply': 'opaque'},
                'releaseArrays_0895d300': {'args': [],
                                           'edits': [0, 8],
                                           'id': 1582972968,
                                           'pc': '0895d300',
                                           'reply': 'opaque'},
                'requestInitialPedestrians': {'args': [],
                                              'edits': [0, 8],
                                              'id': 1582972969,
                                              'pc': '08ad312c',
                                              'reply': 'opaque'},
                'requestInitialWeapons': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972970,
                                          'pc': '08ad317c',
                                          'reply': 'opaque'},
                'resetCameraCollision': {'args': [],
                                         'edits': [0, 8],
                                         'id': 1582972971,
                                         'pc': '089737f8',
                                         'reply': 'opaque'},
                'resetCount_08b3e27c': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972972,
                                        'pc': '08b3e27c',
                                        'reply': 'opaque'},
                'resetCounters_089c7248': {'args': [],
                                           'edits': [0, 8],
                                           'id': 1582972973,
                                           'pc': '089c7248',
                                           'reply': 'opaque'},
                'resetGameClock': {'args': ['u32'],
                                   'edits': [0, 8],
                                   'id': 1582973006,
                                   'pc': '08941918',
                                   'reply': 'opaque'},
                'resetGameTimer': {'args': [],
                                   'edits': [0, 8],
                                   'id': 1582972974,
                                   'pc': '08a11120',
                                   'reply': 'opaque'},
                'resetGenerators': {'args': [],
                                    'edits': [0, 8],
                                    'id': 1582972975,
                                    'pc': '08aed434',
                                    'reply': 'opaque'},
                'resetHudAfterLoad': {'args': ['ptr'],
                                      'edits': [0, 8],
                                      'id': 1582973007,
                                      'pc': '089bacf0',
                                      'reply': 'opaque'},
                'resetMessageQueue': {'args': [],
                                      'edits': [0, 8],
                                      'id': 1582972976,
                                      'pc': '08abaa8c',
                                      'reply': 'opaque'},
                'resetPartConditions': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972977,
                                        'pc': '08afb424',
                                        'reply': 'opaque'},
                'resetParticleRecords': {'args': [],
                                         'edits': [0, 8],
                                         'id': 1582972978,
                                         'pc': '088ff0a0',
                                         'reply': 'opaque'},
                'resetRadar': {'args': ['ptr'],
                               'edits': [0, 8],
                               'id': 1582973008,
                               'pc': '0880cf70',
                               'reply': 'opaque'},
                'resetRecords_08a8606c': {'args': [],
                                          'edits': [0, 8],
                                          'id': 1582972979,
                                          'pc': '08a8606c',
                                          'reply': 'opaque'},
                'resetSceneObjects': {'args': ['ptr'],
                                      'edits': [0, 8],
                                      'id': 1582973009,
                                      'pc': '08953f1c',
                                      'reply': 'opaque'},
                'resetState_088919fc': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972980,
                                        'pc': '088919fc',
                                        'reply': 'opaque'},
                'resetState_088abc44': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972981,
                                        'pc': '088abc44',
                                        'reply': 'opaque'},
                'resetState_0896ce30': {'args': [],
                                        'edits': [0, 8],
                                        'id': 1582972982,
                                        'pc': '0896ce30',
                                        'reply': 'opaque'},
                'resetTables_08a40afc': {'args': [],
                                         'edits': [0, 8],
                                         'id': 1582972983,
                                         'pc': '08a40afc',
                                         'reply': 'opaque'},
                'resetTrafficCounts': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972984,
                                       'pc': '08b41148',
                                       'reply': 'opaque'},
                'resetTrafficState': {'args': [],
                                      'edits': [0, 8],
                                      'id': 1582972985,
                                      'pc': '08b41098',
                                      'reply': 'opaque'},
                'resetTransition': {'args': [],
                                    'edits': [0, 8],
                                    'id': 1582972986,
                                    'pc': '08966dc8',
                                    'reply': 'opaque'},
                'resetVehicles': {'args': [],
                                  'edits': [0, 8],
                                  'id': 1582972987,
                                  'pc': '08ad31cc',
                                  'reply': 'opaque'},
                'setTransitionMode': {'args': ['opaque', 'u32'],
                                      'edits': [0, 8],
                                      'id': 1582973010,
                                      'pc': '08a063cc',
                                      'reply': 'opaque'},
                'showLoadingStep': {'args': ['opaque', 'opaque', 'nullable', 'u32'],
                                    'edits': [0, 8],
                                    'id': 1582973011,
                                    'pc': '0893570c',
                                    'reply': 'opaque'},
                'startMainScript': {'args': [],
                                    'edits': [0, 8],
                                    'id': 1582972988,
                                    'pc': '088634dc',
                                    'reply': 'opaque'},
                'startPoolSelection': {'args': [],
                                       'edits': [0, 8],
                                       'id': 1582972989,
                                       'pc': '08a79bac',
                                       'reply': 'opaque'}},
 'callbacks': 0,
 'capacity': 100,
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
 'group': 'game-start-0230d',
 'proof': 'd0ce88b880d89af718c4924f992016bab3e5bac59a5c0f7f4e92254f693d54fd',
 'roots': {'restartGame': {'args': ['u32'],
                           'depth': 32,
                           'guards': [[0, 128], [24320, 24576]],
                           'pc': '08ac3418',
                           'return': 's32',
                           'rows': 12},
           'startGame': {'args': ['ptr'],
                         'depth': 32,
                         'guards': [[0, 128], [24320, 24576]],
                         'pc': '08ac3e5c',
                         'return': 's32',
                         'rows': 10}},
 'slot': 24576,
 'stack': 24320,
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
        controls='Accepted sprite definition and service addresses of checkpoint 0230.')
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
