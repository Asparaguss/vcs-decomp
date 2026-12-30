"""Exact uncredited SNC helper inventories for the six reviewed 0230 source units.

Use the same checks for both original trials and both clean objects. Nothing in
this module grants review, evidence, checkpoint or address credit.
"""
import struct
from types import SimpleNamespace
import objects
b=SimpleNamespace(obj=objects, sha=objects.sha)


def check(valid, message):
    if not valid:
        raise ValueError(message)


# (translation unit, profile, credited root extents, uncredited local records,
#  exact count of the existing FIXED_STORAGE negative controls).
STORAGE = {'game-start-0230d': ('game_start/start.cpp',
                      'gp16',
                      {'restartGame': (176, 656), 'startGame': (832, 1212)},
                      {'__0F5Qclean_game_startGscenesv': (0,
                                                          44,
                                                          'a1b977e8016a7c61fbd8b4289b0e610c0bd3ed714276006db727c89ff983f446',
                                                          ((4, 7, 'sceneManager'),
                                                           (20, 4, 'createService_08b65b0c'),
                                                           (28, 7, 'sceneManager'))),
                       '__0F5Qclean_game_startFradarv': (44,
                                                         44,
                                                         'a1b977e8016a7c61fbd8b4289b0e610c0bd3ed714276006db727c89ff983f446',
                                                         ((4, 7, 'service_08bb343c'),
                                                          (20, 4, 'createRadarService'),
                                                          (28, 7, 'service_08bb343c'))),
                       '__0F5Qclean_game_startDhudv': (88,
                                                       44,
                                                       'a1b977e8016a7c61fbd8b4289b0e610c0bd3ed714276006db727c89ff983f446',
                                                       ((4, 7, 'service_08bb3438'),
                                                        (20, 4, 'createService_08b657e8'),
                                                        (28, 7, 'service_08bb3438'))),
                       '__0F5Qclean_game_startJempireHudv': (132,
                                                             44,
                                                             'a1b977e8016a7c61fbd8b4289b0e610c0bd3ed714276006db727c89ff983f446',
                                                             ((4, 7, 'service_08bb3460'),
                                                              (20, 4, 'createService_08b671d4'),
                                                              (28, 7, 'service_08bb3460')))},
                      110),
 'hud-timer-0230a': ('hud_timer/timer.cpp',
                     'gp16',
                     {'drawHudTimer': (180, 900)},
                     {'__0F5Mclean_labelsGlabelsv': (0,
                                                     92,
                                                     '2bb743895303410f0bbab92afb8e61ba4afdf14617176ca4a77838f8d2b4c8bd',
                                                     ((4, 7, 'labelService'),
                                                      (32, 4, 'reserveObject_08abe278'),
                                                      (52, 4, 'initLabelService'),
                                                      (64, 7, 'labelService'),
                                                      (68, 7, 'labelService'))),
                      '__0F5Pclean_hud_timerFradarv': (92,
                                                       44,
                                                       'a1b977e8016a7c61fbd8b4289b0e610c0bd3ed714276006db727c89ff983f446',
                                                       ((4, 7, 'service_08bb343c'),
                                                        (20, 4, 'createRadarService'),
                                                        (28, 7, 'service_08bb343c'))),
                      '__0F5Pclean_hud_timerDhudv': (136,
                                                     44,
                                                     'a1b977e8016a7c61fbd8b4289b0e610c0bd3ed714276006db727c89ff983f446',
                                                     ((4, 7, 'service_08bb3438'),
                                                      (20, 4, 'createService_08b657e8'),
                                                      (28, 7, 'service_08bb3438')))},
                     90),
 'radar-destroy-0230b': ('radar_destroy/destroy.cpp',
                         'gp_nosourcedebug1',
                         {'destroyRadar': (204, 816)},
                         {'__0F5Tclean_radar_destroyOdiscardMarkersP65Tclean_radar_destroyKMarkerList': (0,
                                                                                                         64,
                                                                                                         '50f61ac5e74455194a1475b84f00ee6998b93253dbd44b35d6a6ee32de66bab1',
                                                                                                         ((20,
                                                                                                           4,
                                                                                                           'clearMarkers'),
                                                                                                          (40,
                                                                                                           4,
                                                                                                           'releaseBytes'))),
                          '__0F5Tclean_radar_destroyOdestroyMarkersP65Tclean_radar_destroyKMarkerList': (64,
                                                                                                         72,
                                                                                                         '95cd4e3485162d7d1d0b8c20dd62b41db406328ee896c4f58c2a97929ef08451',
                                                                                                         ((28,
                                                                                                           4,
                                                                                                           'clearMarkers'),
                                                                                                          (48,
                                                                                                           4,
                                                                                                           'releaseBytes'))),
                          '__0F5Tclean_radar_destroyOdestroyServiceP65Tclean_radar_destroyFRadar': (136,
                                                                                                    24,
                                                                                                    '64732ef241460170c6ee21081ebdfdb40aeb448a0f567d45c98ebd2fed241f41',
                                                                                                    ((4, 5, 'vtable_08ba8f9c'),
                                                                                                     (8,
                                                                                                      6,
                                                                                                      'vtable_08ba8f9c'))),
                          '__0F5Tclean_radar_destroyQdestroyRadarBaseP65Tclean_radar_destroyFRadar': (160,
                                                                                                      44,
                                                                                                      '45e729199b6a3941863f496e7ea5fff496135271a50724ecf6b3230f8b9d839f',
                                                                                                      ((4,
                                                                                                        5,
                                                                                                        'vtable_08ba900c'),
                                                                                                       (8,
                                                                                                        6,
                                                                                                        'vtable_08ba900c'),
                                                                                                       (20,
                                                                                                        7,
                                                                                                        'service_08bb343c'),
                                                                                                       (24,
                                                                                                        5,
                                                                                                        'vtable_08ba8f9c'),
                                                                                                       (28,
                                                                                                        6,
                                                                                                        'vtable_08ba8f9c')))},
                         99),
 'script-api-0230c': ('script_api/api.cpp',
                      'gp16',
                      {'scriptSlot': (0, 80),
                       'pushScriptValue': (244, 112),
                       'reserveScriptStack': (356, 164),
                       'replaceScriptValue': (520, 104),
                       'copyScriptValue': (624, 92),
                       'scriptTypeName': (716, 44),
                       'pushScriptFormatList': (812, 100),
                       'readScriptPair': (912, 108),
                       'readScriptRaw': (1048, 100),
                       'readScriptIndex': (1148, 116),
                       'pushScriptEnvironment': (1264, 136),
                       'assignScriptRaw': (1428, 120),
                       'assignScriptIndex': (1548, 132),
                       'runScriptCall': (1680, 32),
                       'callScriptProtected': (1712, 144),
                       'loadScript': (1856, 116),
                       'dumpScript': (1972, 116),
                       'setScriptThreshold': (2116, 108),
                       'joinScriptValues': (2224, 204),
                       'scriptCapture': (2428, 212)},
                      {'__0F5Qclean_script_apiJstackRoomP65Sclean_script_stateFState': (80,
                                                                                        16,
                                                                                        '653c1bc9274200d1b0b7f89843dccef1976075bb8d1619a8be0d45a964f517e1',
                                                                                        ()),
                       '__0F5Qclean_script_apiLensureStackP65Sclean_script_stateFStatei': (96,
                                                                                           72,
                                                                                           '09d6f555dd3224ad128f132f5426e68013394a711392012a4e328508b23eb77e',
                                                                                           ((52, 4, 'growScriptStack'),)),
                       '__0F5Qclean_script_apiIraiseTopP65Sclean_script_stateFState': (168,
                                                                                       76,
                                                                                       '889fd305ee85018a3143e4169b7147e31f1c61a8782e405ba5e4fdd2edb846e3',
                                                                                       ((40, 4, 'growScriptStack'),)),
                       '__0F5Qclean_script_apiMcollectIfDueP65Sclean_script_stateFState': (760,
                                                                                           52,
                                                                                           'efbb5b20fdab154d2ddba3b58a07fe0f0243775519468973a8cf02d61805a316',
                                                                                           ((32, 4, 'stepScriptCollector'),)),
                       '__0F5Qclean_script_apiJfindEntryP65Sclean_script_stateFTableP65Sclean_script_stateFValue': (1020,
                                                                                                                    28,
                                                                                                                    '971204856bc0e3d309a21f0f9d1623ba3589d90ee404c444966cb422b34223e4',
                                                                                                                    ((8,
                                                                                                                      4,
                                                                                                                      'lookupConstant'),)),
                       '__0F5Qclean_script_apiIaddEntryP65Sclean_script_stateFStateP65Sclean_script_stateFTableP65Sclean_script_stateFValue': (1400,
                                                                                                                                               28,
                                                                                                                                               '971204856bc0e3d309a21f0f9d1623ba3589d90ee404c444966cb422b34223e4',
                                                                                                                                               ((8,
                                                                                                                                                 4,
                                                                                                                                                 'insertConstant'),)),
                       '__0F5Qclean_script_apiOsetMemoryLimitP65Sclean_script_stateFStateUi': (2088,
                                                                                               28,
                                                                                               'ff93dc6829962a592e524ed166093d3bdb14cb891fb754665ce90a7fcc117fe6',
                                                                                               ())},
                      210),
 'script-auxiliary-0230c': ('script_auxiliary/auxiliary.cpp',
                            'gp16',
                            {'scriptArgumentError': (0, 200),
                             'scriptExpectedError': (200, 124),
                             'scriptTypeError': (324, 68),
                             'pushScriptPosition': (392, 120),
                             'createNamedMetatable': (544, 184),
                             'pushNamedMetatable': (728, 48),
                             'checkNamedData': (776, 172),
                             'pushMetatableField': (948, 144),
                             'callMetatableField': (1164, 160),
                             'registerScriptLibrary': (1324, 344),
                             'pushCountTable': (1668, 180),
                             'setElementCount': (1848, 260),
                             'elementCount': (2108, 284),
                             'emptyTextBuffer': (2392, 104),
                             'balanceTextPieces': (2496, 216),
                             'prepareTextBuffer': (2712, 56),
                             'appendBufferText': (2768, 148),
                             'finishTextBuffer': (2916, 56),
                             'appendTopText': (2972, 216),
                             'reportReadFailure': (3188, 124),
                             'loadScriptText': (3312, 44),
                             'reportScriptFailure': (3356, 192),
                             'runScriptFile': (3548, 48),
                             'runScriptChunk': (3596, 48),
                             'runScriptText': (3644, 72)},
                            {'__0F5Wclean_script_auxiliaryJpopScriptP65Sclean_script_stateFStatei': (512,
                                                                                                     32,
                                                                                                     'a09f81b96a6afe7c151d2207638d9fe8733de512be019995609c4f636cf304e9',
                                                                                                     ((12,
                                                                                                       4,
                                                                                                       'scriptSetTop'),)),
                             '__0F5Wclean_script_auxiliaryNabsoluteIndexP65Sclean_script_stateFStatei': (1092,
                                                                                                         72,
                                                                                                         'f681d5b28594dea9bdde298a1989801bd08bb572eb0020595f2b945c42709985',
                                                                                                         ((40,
                                                                                                           4,
                                                                                                           'scriptArgumentCount'),))},
                            180),
 'script-nodes-0230b': ('script_nodes/nodes.cpp',
                        'gp16',
                        {'lookupConstant': (1936, 168),
                         'scriptKeyPosition': (36, 200),
                         'nextScriptKey': (252, 348),
                         'allocateScriptNodes': (600, 252),
                         'insertConstant': (2104, 188),
                         'resizeScriptTable': (880, 536),
                         'newScriptTable': (1416, 172),
                         'createScriptNode': (1588, 348)},
                        {'__0F5Sclean_script_nodesHmappingP65Sclean_script_stateFTable': (0,
                                                                                          8,
                                                                                          'e7f105b76f82936ad81b02ee2a012dbcfe69ed893238588250523d37b6504efa',
                                                                                          ()),
                         '__0F5Sclean_script_nodesJfindEntryP65Sclean_script_stateFTableP65Sclean_script_stateFValue': (8,
                                                                                                                        28,
                                                                                                                        '971204856bc0e3d309a21f0f9d1623ba3589d90ee404c444966cb422b34223e4',
                                                                                                                        ((8,
                                                                                                                          4,
                                                                                                                          'lookupConstant'),)),
                         '__0F5Sclean_script_nodesJnodeCountP65Sclean_script_stateFTable': (236,
                                                                                            16,
                                                                                            '485573561603db7ac846a31c14287dbed290830b2f46a6afb50a7397cf31b2c0',
                                                                                            ()),
                         '__0F5Sclean_script_nodesIaddEntryP65Sclean_script_stateFStateP65Sclean_script_stateFTableP65Sclean_script_stateFValue': (852,
                                                                                                                                                   28,
                                                                                                                                                   '971204856bc0e3d309a21f0f9d1623ba3589d90ee404c444966cb422b34223e4',
                                                                                                                                                   ((8,
                                                                                                                                                     4,
                                                                                                                                                     'insertConstant'),))},
                        96)}

# (text bytes, text SHA-256, REL count, REL SHA-256, distinct tracked symbols).
IMAGES = {'game-start-0230d': (2044,
                      '36ff6f88e1282eccba365a2ea9fd45dc2a48aa8890a513299cd1a901cc803e21',
                      225,
                      '5010939aeb6d91ed1fcc4ae8ccf96ecce2e1d396f5a60d36f07485ace9403d54',
                      120),
 'hud-timer-0230a': (1080,
                     '891f0890a18dc78a710fdf881f0045dce26722330ac7a740303f7a51a6a34462',
                     65,
                     '8918bfbaa8b7990b098aaaffe0e1a4680f783326e18caec9ec4b2cc675cccaeb',
                     39),
 'radar-destroy-0230b': (1020,
                         '2b6a35fbadacda4eb223a03c29cc6cb35417ce318688ceb19501e735dc10dbbb',
                         75,
                         '273e3db6e5b63215d38e3da436b90a4c6a02aad859007fcab0df1862779bbfb3',
                         13),
 'script-api-0230c': (2640,
                      '7edbf9de54e09e479475ea32c20ef504405d75cc48edbe1dbe3b63874d35ad50',
                      43,
                      '80ccd8e01f2348485bd9b06e2038d747204608df53a5aa97f447990729cfb81b',
                      49),
 'script-auxiliary-0230c': (3716,
                            '842084b8e2a68b7612d1142d2d7fbfbdb43b7649dd10f277d85b5634011fcdb7',
                            156,
                            '8319547476caeed720680cab188980c923e74463c88b26625c2b5ac5d85cc099',
                            82),
 'script-nodes-0230b': (2292,
                        'e860edb4cf9e76e1c2fed37aaeeb600971828b2f81dbde197ab4d8fbc01a7531',
                        38,
                        'e2dc219fec15497ece724082fbb04bcfaa0ec7f1cbff596b5b874143cd67d70f',
                        28)}

TIMER = 'hud-timer-0230a'
RADAR = 'radar-destroy-0230b'
# Name, size and digest. No executable REL sections accompany these two bodies.
WEAK = (('__0o5Pclean_hud_timerFColorctUcNDB', 40, 'ac4c5d7a817b9f5fa5433401ff64c607aadcdfced5a6996d92e6593739cb4e14'),
 ('__0f5Pclean_hud_timerFColorDgetvK', 8, 'e7f105b76f82936ad81b02ee2a012dbcfe69ed893238588250523d37b6504efa'))

# Only these slots in these two local destructors admit R_MIPS_HI16/LO16.
# Each value also fixes the exact register encoding and zero addend.
RADAR_SITES = {('__0F5Tclean_radar_destroyOdestroyServiceP65Tclean_radar_destroyFRadar', 4, 5, 'vtable_08ba8f9c'): 1006960640,
 ('__0F5Tclean_radar_destroyOdestroyServiceP65Tclean_radar_destroyFRadar', 8, 6, 'vtable_08ba8f9c'): 614793216,
 ('__0F5Tclean_radar_destroyQdestroyRadarBaseP65Tclean_radar_destroyFRadar', 4, 5, 'vtable_08ba900c'): 1006960640,
 ('__0F5Tclean_radar_destroyQdestroyRadarBaseP65Tclean_radar_destroyFRadar', 8, 6, 'vtable_08ba900c'): 614793216,
 ('__0F5Tclean_radar_destroyQdestroyRadarBaseP65Tclean_radar_destroyFRadar', 24, 5, 'vtable_08ba8f9c'): 1006960640,
 ('__0F5Tclean_radar_destroyQdestroyRadarBaseP65Tclean_radar_destroyFRadar', 28, 6, 'vtable_08ba8f9c'): 614793216}


def radar_pair(group, key, site, kind, symbol, word):
    return group == RADAR and RADAR_SITES.get((key, site, kind, symbol)) == word


def validate(group, raw):
    """Check all executable and weak records, including those omitted by Elf.functions()."""
    if group not in STORAGE:
        return
    _, _, roots, local, _ = STORAGE[group]
    size, text_pin, nrel, rel_pin, nsym = IMAGES[group]
    weak = WEAK if group == TIMER else ()
    elf = b.obj.Elf(raw)
    code = [sec for sec in elf.sections if sec.executable]
    wanted = [(1, '.text', size, text_pin)] + [
        (10 + j, '.gnu.linkonce.t.' + name, length, pin)
        for j, (name, length, pin) in enumerate(weak)]
    check([(s.index, s.name, s.size, b.sha(elf.section(s))) for s in code] == wanted
          and all((s.kind, s.flags, s.align, s.addr, s.link, s.info, s.entry)
                  == (1, 6, 4, 0, 0, 0, 0) for s in code), 'Unexpected executable section ' + group)
    idx = 10 + len(weak)
    tab = elf.sections[idx]
    check((tab.name, tab.kind, tab.entry, tab.link) == ('.symtab', 2, 16, idx + 1)
          and elf.names['.symtab'].index == idx, 'Unexpected symbol table ' + group)
    indices = {s.index for s in code}
    rels = [s for s in elf.sections if s.kind in (4, 9) and s.info in indices]
    check(len(rels) == 1, 'Additional or missing executable relocation section ' + group)
    rel = rels[0]
    check((rel.index, rel.kind, rel.name, rel.info, rel.link, rel.flags, rel.addr,
           rel.align, rel.entry, rel.size, b.sha(elf.section(rel))) ==
          (idx + 4, 9, '.rel.text', 1, idx, 0, 0, 4, 8, 8 * nrel, rel_pin),
          'Executable relocation table changed ' + group)

    expected = {name: (1, offset, length, 18) for name, (offset, length) in roots.items()}
    for name, (offset, length, _, _) in local.items():
        expected[name] = (1, offset, length, 2)
    for j, (name, length, _) in enumerate(weak):
        expected[name] = (10 + j, 0, length, 34)
    actual = [s for s in elf.symbols if (s.section in indices and s.kind != 3) or s.kind == 34]
    check(len(actual) == len(expected)
          and {s.name: (s.section, s.offset, s.length, s.kind) for s in actual} == expected,
          'Executable symbols, bindings or extents changed ' + group)

    # .rel.text pins the symbol indices. Bind every referenced name to the
    # correct class. Root and helper checks also compare the ordered REL names.
    for site, info in struct.iter_unpack('<II', elf.section(rel)):
        check(info >> 8 < len(elf.symbols) and site < size and site % 4 == 0,
              'Invalid executable relocation ' + group)
        target = elf.symbols[info >> 8]
        if target.name not in roots:
            check(target.name and target.name not in local and target.name not in {k for k, _, _ in weak}
                  and (target.section, target.kind, target.length, target.offset) == (0, 16, 0, 0),
                  'Unexpected external target ' + group)
            expected[target.name] = (0, 0, 0, 16)
    tracked = [(j, s) for j, s in enumerate(elf.symbols) if s.name in expected]
    check(len(tracked) == len(expected) == nsym
          and all((s.section, s.offset, s.length, s.kind) == expected[s.name]
                  and raw[tab.offset + 16 * j + 13] == 0 for j, s in tracked),
          'Executable binding, identity or symbol visibility changed ' + group)
    return code, rel, tab, tracked


def controls(group, raw, reject):
    code, rel, tab, tracked = validate(group, raw)

    def flip(label, offset):
        reject(group + '-elf-' + label, validate, group,
               raw[:offset] + bytes([raw[offset] ^ 1]) + raw[offset + 1:])

    for sec in (*code, rel):
        # Both ends of the root section, all weak words, every executable REL word.
        positions = (0, sec.size - 4) if sec.index == 1 else range(0, sec.size, 4)
        for at in positions:
            flip('section-%d-%d' % (sec.index, at), sec.offset + at)
    for j, _ in tracked:
        flip('binding-%d' % j, tab.offset + 16 * j + 12)
        flip('visibility-%d' % j, tab.offset + 16 * j + 13)


def count(groups):
    extra = sum(n // 4 for _, n, _ in WEAK) if TIMER in groups else 0
    return extra + sum(2 + 2 * nrel + 2 * nsym for k, (_, _, nrel, _, nsym)
                       in IMAGES.items() if k in groups)


def verify_helpers(name,functions,selected):
    if name in STORAGE:
        _,_,roots,local,_=STORAGE[name]
        check(set(selected)==set(roots) and len(selected)==len(roots)
              and set(functions)==roots.keys()|local.keys(),
              'Unexpected storage members or local credit')
        for key,(offset,size) in roots.items():
            fn=functions[key]
            check(fn.name==key and fn.section=='.text' and fn.offset==offset and len(fn.body)==size,
                  'Unexpected storage root extent '+key)
        for key,(offset,size,digest,relocs) in local.items():
            fn=functions[key]
            check(fn.name==key and fn.section=='.text' and fn.offset==offset and len(fn.body)==size
                  and b.sha(fn.body)==digest and fn.relocs==relocs,'Changed storage helper '+key)
            for site,kind,symbol in relocs:
                w=b.obj.word(fn.body,site)
                check((kind==4 and w==0x0c000000) or
                      (kind==7 and (w>>21)&31==28 and not w&65535) or
                      radar_pair(name,key,site,kind,symbol,w),
                      'Invalid storage helper reference '+symbol)
        return
    raise ValueError(name)

def member_tests(name,raw,selected,reject):
    from dataclasses import replace
    functions=objects.Elf(raw).functions()
    verify_helpers(name,functions,selected)
    controls(name,raw,reject)
    if name in STORAGE:
        local=STORAGE[name][3]
        def fail(label,fns=functions,names=selected):
            reject(name+'-'+label,verify_helpers,name,fns,names)
        member=sorted(selected)[0]
        fail('duplicate',names=[*selected,member])
        fail('extra',fns={**functions,'other':replace(functions[member],name='other')})
        for key in (*sorted(selected),*local):
            fn=functions[key]
            def mutate(label,**kw):
                fail(key+'-'+label,fns={**functions,key:replace(fn,**kw)})
            fail(key+'-missing',fns={k:v for k,v in functions.items() if k!=key})
            mutate('name',name='other')
            mutate('section',section='.other')
            mutate('offset',offset=fn.offset+4)
            mutate('size',body=fn.body[:-4])
            if key in selected:
                fail(key+'-lost',names=selected-{key})
            else:
                fail(key+'-credit',names=selected|{key})
                fail(key+'-substitute',names=(selected-{member})|{key})
                mutate('body',body=bytes([fn.body[0]^1])+fn.body[1:])
                mutate('relocation',relocs=((0,4,member),))
                if name in STORAGE:
                    for j,(at,kind,symbol) in enumerate(fn.relocs):
                        label='reference-'+str(j)
                        before,after=fn.relocs[:j],fn.relocs[j+1:]
                        mutate(label+'-drop',relocs=before+after)
                        mutate(label+'-site',relocs=before+((at+4,kind,symbol),)+after)
                        mutate(label+'-kind',relocs=before+((at,4 if kind==5 else 5,symbol),)+after)
                        mutate(label+'-target',relocs=before+((at,kind,member),)+after)
                        mutate(label+'-addend',body=fn.body[:at]+bytes([fn.body[at]^1])+fn.body[at+1:])
        return
