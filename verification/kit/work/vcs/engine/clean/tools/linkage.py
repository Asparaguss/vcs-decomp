"""Independent LLD replay of source ranges plus exact target-aware objdiff."""
from objects import *
import re
import jump_tables

def align(n,a):return (n+a-1)&-a

def relocatable(units,layout=None):
    """Emit ELF32 REL from whole SNC functions. Leave unresolved positions
    visibly unfilled. Never use any original instruction to fill a gap.
    The container uses the linker adapter's MIPS II flags, while the
    untouched SNC artifact stays beside the report.
    """
    assert units and all(n and f.name==n for n,f in units.items())
    pieces={}; text=bytearray()
    for name,f in units.items():
        first=layout[name] if layout is not None else len(text)
        assert first>=len(text) and not first%4 and len(f.body)%4==0
        text.extend(b'\xa5'*(first-len(text)))
        text.extend(f.body)
        pieces[name]=first
    strings=bytearray(1)
    symbols=bytearray(16)
    names=list(units)+sorted({n for f in units.values() for _,_,n in f.relocs if n not in units})
    name_id={n:i+1 for i,n in enumerate(names)}
    for name in names:
        assert name
        idx=len(strings)
        strings.extend(name.encode('ascii')+b'\0')
        present=name in units
        symbols.extend(struct.pack('<IIIBBH',idx,pieces.get(name,0),len(units[name].body) if present else 0,
                                    18 if present else 16,0,int(present)))
    reloc=bytearray()
    for name,f in units.items():
        for i,k,target in f.relocs:
            assert 0<=i<=len(f.body)-4 and i%4==0
            reloc.extend(struct.pack('<II',pieces[name]+i,(name_id[target]<<8)|k))
    section_names=['','.text','.rel.text','.symtab','.strtab','.shstrtab']
    shstr=bytearray()
    for s in section_names: shstr.extend(s.encode()+b'\0')
    offset=52
    headers=bytearray(40)
    data=bytearray(offset)
    for name,payload,t,flags,link,info,a,ent in [
           ('.text',text,1,6,0,0,4,0),('.rel.text',reloc,9,0,3,1,4,8),
           ('.symtab',symbols,2,0,4,1,4,16),('.strtab',strings,3,0,0,0,1,0),
           ('.shstrtab',shstr,3,0,0,0,1,0)]:
        data.extend(bytes(-len(data)%a))
        headers.extend(struct.pack('<10I',shstr.index(name.encode()+b'\0'),t,flags,0,len(data),
                                    len(payload),link,info,a,ent))
        data.extend(payload)
    data.extend(bytes(-len(data)%4))
    struct.pack_into('<16sHHIIIIIHHHHHH',data,0,b'\x7fELF\1\1\1',1,8,1,0,0,len(data),0x10001001,52,0,0,40,6,5)
    data.extend(headers)
    check=Elf(data).functions()
    assert check.keys()==units.keys()
    for n,f in units.items():
        assert check[n].body==f.body and check[n].relocs==f.relocs and check[n].offset==pieces[n]
    return bytes(data)

def link(ref,accepted,symbols,dest,base,tables=None):
    """Place source-only function bodies at their original offsets. Inputs
    needed for other symbols are addresses only. The output is a comparison
    fragment with no bootable module, startup, data, imports or fallback code.
    """
    assert base%4096==0 and base>=BASE
    units={f.name:f for pc,f in sorted(accepted.items())}
    assert len(units)==len(accepted)
    required={name for f in units.values() for _,_,name in f.relocs}
    assert all(n in symbols for n in required) and all(f.name in symbols and symbols[f.name]==pc for pc,f in accepted.items())
    assert all(re.fullmatch(r'[A-Za-z_][A-Za-z_0-9]*',n) for n in required)
    layout={f.name:pc-BASE for pc,f in accepted.items()}
    obj=relocatable(units,layout)
    dest.mkdir(exist_ok=False,parents=True)
    (dest/'slice.o').write_bytes(obj)
    tables=tables or {}
    table_symbols={r['alias'] for r in tables.values()}
    assert table_symbols<=required
    inputs=['slice.o']
    if tables:
        table_data=jump_tables.relocatable_tables(tables)
        (dest/'cases.o').write_bytes(table_data)
        inputs.append('cases.o')
    script=[f'_gp = 0x{base+ref.gp:08x};']
    script.extend(f'{n} = 0x{base+symbols[n]-BASE:08x};' for n in sorted(required-set(units)-table_symbols))
    script.extend(['SECTIONS {',f'  .text 0x{base:08x} : {{ KEEP(*(.text)) }}'])
    if tables:
        ro=jump_tables.layout(tables)[0]-BASE+base
        script.append(f'  .rodata 0x{ro:08x} : {{ KEEP(*(.rodata)) }}')
    script.extend(['  /DISCARD/ : { *(.comment) *(.note*) }','}'])
    (dest/'slice.ld').write_text('\n'.join(script)+'\n',encoding='ascii')
    command=['ld.lld','-m','elf32ltsmip','-T','slice.ld','-e','0','--no-relax','-o','slice.elf',*inputs]
    with tempfile.TemporaryDirectory(dir=WORK/'tmp',prefix='cl') as d:
        wd=Path(d)
        for f in inputs+['slice.ld']:(wd/f).write_bytes((dest/f).read_bytes())
        msg=execute([ZIG,*command],wd)
        assert not msg,msg
        elf=(wd/'slice.elf').read_bytes()
    (dest/'slice.elf').write_bytes(elf)
    linked=Elf(elf)
    body=linked.section('.text')
    assert linked.names['.text'].addr==base
    syms={s.name:s for s in linked.symbols}
    assert syms['_gp'].offset==base+ref.gp
    extra={}
    if tables:
        placed=linked.section('.rodata')
        assert linked.names['.rodata'].addr==ro and placed==jump_tables.image(tables,base)
        for rec in tables.values():
            sym=syms[rec['alias']]
            assert sym.offset==rec['address']-BASE+base and sym.length==rec['bytes']
        extra=dict(table_object=sha(table_data),table_payload=sha(placed),
                   table_words=sum(len(r['offsets']) for r in tables.values()))
    cursor=0
    count=0
    for pc,f in sorted(accepted.items()):
        off=pc-BASE
        assert syms[f.name].offset==base+off and syms[f.name].length==len(f.body)
        assert body[cursor:off]==b'\xa5'*(off-cursor)
        expected,_=bind(ref,pc,f,symbols,base)
        assert body[off:off+len(expected)]==expected,(hex(pc),f.name,base)
        cursor=off+len(expected)
        count+=len(expected)
    assert cursor==len(body)
    return dict(base=f'{base:08x}',words_compared=count//4,functions=len(accepted),
                linker_command=['zig',*command],input_sha256=sha(obj),elf_sha256=sha(elf),text_sha256=sha(body),
                unmapped_fill='a5',used_original_fallback=False,complete_image=False,**extra)

def objdiff_exact(ref,accepted,symbols,dest):
    """Score only after independent place, type and destination checks.
    Form the reference object from verified original opcodes and targets.
    """
    dest.mkdir(exist_ok=False,parents=True)
    original={}; candidates={}
    for pc,fn in sorted(accepted.items()):
        assert bind(ref,pc,fn,symbols)[0]==ref.text[pc-BASE:pc-BASE+len(fn.body)]
        target=bytearray(ref.text[pc-BASE:pc-BASE+len(fn.body)])
        for i,k,name in fn.relocs:
            w=word(target,i)
            assert k in (2,4,5,6,7)
            cleared=0 if k==2 else w & (0xfc000000 if k==4 else 0xffff0000)
            if k==7:
                # Derive the component from the original signed GP displacement.
                # Every nonzero addend also needs an explicit owner and field.
                component=BASE+ref.gp+signed16(w)-symbols[name]
                assert component==GP_FIELDS.get((pc+i,name),0),(fn.name,i,name,component)
                cleared|=component&65535
            struct.pack_into('<I',target,i,cleared)
        assert bytes(target)==fn.body,(fn.name,'unbound object mismatch before objdiff')
        original[fn.name]=Function(fn.name,bytes(target),fn.relocs,'.text',0)
        candidates[fn.name]=fn
    for file,items in [('target.o',original),('compiled.o',candidates)]:
        (dest/file).write_bytes(relocatable(items))
    cmd=['diff','-1','target.o','-2','compiled.o','--format','json','-o','diff.json']
    msg=execute([CLI,*cmd],dest)
    content=json.loads((dest/'diff.json').read_bytes())
    scores={s['name']:s['match_percent'] for s in content['left']['symbols'] if s['name'] in original}
    assert scores.keys()==original.keys() and set(scores.values())=={100.0},(len(scores),len(original))
    return dict(functions=len(scores),normalized_exact=len(scores),diagnostic=True,command=['objdiff-cli',*cmd],
                output_sha256=filehash(dest/'diff.json'))
