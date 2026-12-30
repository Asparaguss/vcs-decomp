"""Verify compiler-generated MIPS switch tables and preserve their REL targets.

All .rodata input comes from SNC. Binding converts an addend relative to the
object's .text section into a local offset inside its declared owner. The
original PRX is read for comparisons only, including each table relocation.
"""
from objects import *
from dataclasses import replace
import re

def symbol_for(name):return 'cases_'+name

def extract(ref,elf,unit,declared,owner):
    funcs=elf.functions()
    local={s.name:s for s in elf.symbols if s.name.startswith('$LSW_')}
    wanted={name for name in funcs if symbol_for(name) in declared}
    if not local and not wanted:return funcs,{}
    require(len(local)==len(wanted)>0,'switch local count')
    require(len(local)==sum(s.name.startswith('$LSW_') for s in elf.symbols),'duplicate switch symbols')
    ro=elf.names['.rodata']
    text=elf.names['.text']
    require(ro.kind==1 and ro.flags==2 and text.executable,'switch section')
    data=elf.section(ro)
    rel=elf.names['.rel.rodata']
    require(rel.kind==9 and rel.entry==8 and rel.info==ro.index and
            rel.link==elf.names['.symtab'].index,'switch relocation section')
    fixups={}
    for site,ident in struct.iter_unpack('<II',elf.section(rel)):
        require(ident&255==2 and ident>>8<len(elf.symbols),'switch absolute relocation')
        target=elf.symbols[ident>>8]
        require(target.kind==3 and target.section==text.index and target.offset==0 and
                not target.name,'switch target section')
        require(not site%4 and 0<=site<ro.size and site not in fixups,'table site')
        fixups[site]=word(data,site)
    require(fixups and ro.size%4==0,'table empty')
    records={};assigned=set();covered=set()
    original=ref.byname['.rodata']
    raw_ref=ref.data(original.name)
    reference_fixes=dict(ref.rel[original.name])
    for name in sorted(wanted):
        f=funcs[name]
        references=[(i,k,t) for i,k,t in f.relocs if t in local]
        require(len(references)==2 and references[0][1]==5 and references[1][1]==6
                and references[0][2]==references[1][2],'local pair')
        a,_,label=references[0]
        b=references[1][0]
        require(re.fullmatch(r'\$LSW_[1-9]\d*',label) and label not in assigned,'local name')
        assigned.add(label)
        l=local[label]
        require(l.kind==0 and l.section==ro.index and not l.offset%4 and l.length>=8 and
                not l.length%4 and l.offset+l.length<=ro.size,'table symbol')
        require(b==a+8 and word(f.body,a)==0x3c010000 and word(f.body,b)==0x8c210000 and
                (word(f.body,a+4)&0xffe0ffff)==0x00200821,
                'indexed switch dispatch')
        index=word(f.body,a+4)>>16&31
        require(word(f.body,a-4)==(index<<16|index<<11|2<<6),'switch index scale')
        alias=symbol_for(name)
        object_pc=declared[name]
        address=declared[alias]
        jump=b+4
        if object_pc==0x0881651c:
            # drawDirection reuses the unscaled octant after the switch.
            require((address,l.length,index,a)==(0x08b745d8,32,17,0xd0) and
                    word(f.body,jump)==(index<<16|index<<11|2<<6|3) and
                    word(f.body,jump+8)==0x44846000,'direction index restoration')
            jump+=4
        require(word(f.body,jump)==0x00200008,'indexed switch jump')
        off=address-BASE-original.addr
        require(0<=off<original.size and not address%4,'switch address')
        cases=[];pos=l.offset
        while pos in fixups:
            # Consecutive tables can follow each other without alignment bytes.
            if pos!=l.offset and any(s.offset==pos for s in local.values()):break
            require(pos not in covered,'ambiguous table ownership')
            covered.add(pos)
            delta=fixups[pos]-f.offset
            require(0<=delta<len(f.body) and delta%4==0,'case target outside function')
            rva=address-BASE+pos-l.offset
            require(reference_fixes.get(rva)==2,'stock table relocation or segment')
            require(word(raw_ref,rva-original.addr)==object_pc-BASE+delta,'stock case address')
            cases.append(delta)
            pos+=4
        require(len(cases)*4==l.length,'truncated table')
        # A range test precedes the HI16 load. Its immediate must describe
        # exactly the number of records present, including default slots.
        if object_pc==0x088b55e4:
            # The remainder count is one-based. SNC copies the tested
            # register into t1 in the branch delay slot, then scales t1.
            require((address,len(cases),a,index,len(f.body))==(0x08b7a878,11,0x154,9,1136),
                    'path table owner and extent')
            require(struct.unpack_from('<4I',f.body,a-20)==
                    (0x2525ffff,0x2ca9000b,0x112000a4,0x00a04825)
                    and word(f.body,jump+4)==0x90850000,'path count handoff')
            require(cases==sorted(cases,reverse=True) and len(set(cases))==11
                    and cases[-1]==0x168 and cases[0]<0x3dc,'path fallthrough order')
        elif object_pc==0x08aeecf8:
            # Two signed bounds on the retained ID. The upper test and the
            # zero-based index both occupy branch delay slots.
            require((name,address,len(cases),a,index,len(f.body))==
                    ('sessionVehicleAllowed',0x08b84538,106,0x120,4,492),'vehicle table owner')
            require(struct.unpack_from('<5I',f.body,a-24)==
                    (0x2a0400ab,0x1480000d,0x2a040115,0x1080000b,0x2604ff55)
                    and word(f.body,jump+4)==0,'vehicle inclusive ID range')
            require(Counter(cases)=={0x134:13,0x154:13,0x174:9,0x198:7,0x1bc:11,0x144:53}
                    and struct.unpack_from('<2I',f.body,0x144)==(0x10000025,0x00001025),
                    'vehicle tiers and default return')
        elif object_pc==0x08abd1f8:
            # Test (kind-1) as unsigned in a1 and compute the same index
            # again in a0 in the branch delay slot. Kinds 5–9 take the default.
            require((name,address,len(cases),a,index,len(f.body))==
                    ('dischargeTo',0x08b83068,11,0x3c,4,308),'expression table owner')
            require(struct.unpack_from('<5I',f.body,a-24)==
                    (0x8e240000,0x2485ffff,0x2ca5000b,0x10a0003a,0x2484ffff)
                    and word(f.body,jump+4)==0,'expression kind or default branch')
            require(cases==[0x50,0x70,0x70,0x98]+[0x11c]*5+[0xb4,0xf0],
                    'expression result case destinations')
        else:
            bound=[i for i in range(max(0,a-32),a,4) if word(f.body,i)>>26==11 and
                   (word(f.body,i)>>21&31)==index and word(f.body,i)&65535==len(cases)]
            require(len(bound)==1,'case count')
        sites=[pos for pos in fixups if l.offset<=pos<l.offset+l.length]
        require(sites==list(range(l.offset,l.offset+l.length,4)),'table object REL order')
        sites=[pos for pos in reference_fixes if address-BASE<=pos<address-BASE+l.length]
        require(sites==list(range(address-BASE,address-BASE+l.length,4)),'table PRX REL order')
        funcs[name]=replace(f,relocs=tuple((i,k,alias if target==label else target) for i,k,target in f.relocs))
        records[name]=dict(unit=unit,alias=alias,symbol=label,pc=object_pc,address=address,
             local_offset=l.offset,offsets=cases,bytes=4*len(cases),kind=2,
             original_sha256=sha(raw_ref[off:off+4*len(cases)]))
    require(assigned==set(local) and covered==set(fixups),'orphan switch symbol or row')
    # Per-table checks alone allow the last entry of A and first of B to
    # trade places in .rel.rodata. Require the module's actual sequence
    # projected onto every table supplied by this translation unit.
    rank={rva:k for k,(rva,_) in enumerate(ref.rel[original.name])}
    order={rec['local_offset']+i:rank[rec['address']-BASE+i]
           for rec in records.values() for i in range(0,rec['bytes'],4)}
    require(len(order)==len(fixups) and [order[i] for i in fixups]==sorted(set(order.values())),
            'translation unit switch relocation order')
    require(all(i in covered or word(data,i)==0 for i in range(0,ro.size,4)),'unexpected switch payload')
    require(set(records)<=set(owner),'unregistered owner')
    return funcs,records

def layout(records):
    assert records
    low=min(row['address'] for row in records.values())
    high=max(row['address']+row['bytes'] for row in records.values())
    return low,high

def image(records,base,linked=True):
    low,high=layout(records)
    data=bytearray(b'\xa5'*(high-low))
    end=0
    for name,r in sorted(records.items(),key=lambda x:x[1]['address']):
        start=r['address']-low
        assert start>=end and start%4==0
        for i,addend in enumerate(r['offsets']):
            value=(r['pc']-BASE+base if linked else 0)+addend
            struct.pack_into('<I',data,start+4*i,value)
        end=start+r['bytes']
    assert end==len(data)
    return bytes(data)

def relocatable_tables(records):
    """Emit one read-only data object. Every word has a table-owner R_MIPS_32
    relocation against a function defined in the separately compiled slice."""
    low,_=layout(records)
    names=sorted(records)
    strings=bytearray(1)
    syms=bytearray(16)
    reloc=bytearray()
    for i,name in enumerate(names):
        r=records[name]
        for s,off,length,info,idx in [(name,0,0,16,0),(r['alias'],r['address']-low,r['bytes'],17,1)]:
            pos=len(strings)
            strings.extend(s.encode('ascii')+b'\0')
            syms.extend(struct.pack('<IIIBBH',pos,off,length,info,0,idx))
        for j in range(len(r['offsets'])):
            reloc.extend(struct.pack('<II',r['address']-low+4*j,((i*2+1)<<8)|2))
    names_table=b'\0.rodata\0.rel.rodata\0.symtab\0.strtab\0.shstrtab\0'
    buf=bytearray(52);headers=bytearray(40)
    for name,payload,t,flags,link,info,a,ent in [
           ('.rodata',image(records,0,False),1,2,0,0,4,0),('.rel.rodata',reloc,9,0,3,1,4,8),
           ('.symtab',syms,2,0,4,1,4,16),('.strtab',strings,3,0,0,0,1,0),
           ('.shstrtab',names_table,3,0,0,0,1,0)]:
        buf.extend(bytes(-len(buf)%a))
        headers.extend(struct.pack('<10I',names_table.index(name.encode()+b'\0'),t,flags,0,len(buf),
                                   len(payload),link,info,a,ent))
        buf.extend(payload)
    buf.extend(bytes(-len(buf)%4))
    struct.pack_into('<16sHHIIIIIHHHHHH',buf,0,b'\x7fELF\1\1\1',1,8,1,0,0,len(buf),0x10001001,52,0,0,40,6,5)
    buf.extend(headers)
    return bytes(buf)
