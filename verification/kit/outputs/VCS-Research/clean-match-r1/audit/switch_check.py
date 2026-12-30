"""Independent switch verification from real, unaltered SNC objects.

The implementation has no clean-project imports. It separately establishes
table sizes from local ELF symbols, maps .text-relative case destinations
and compares slots in each runtime ELF to the original PRX relocation records.
"""
from dataclasses import replace
from collections import Counter
import struct
from disc import require,sha
from layout import BASE,read_name
from snc_check import load,number,inside

def records(raw,linked=False):
    require(raw[:7]==b'\x7fELF\x01\x01\x01' and struct.unpack_from('<HH',raw,16)==(2 if linked else 1,8),'switch ELF')
    h=struct.unpack_from('<16sHHIIIIIHHHHHH',raw)
    sh,width,n,names=h[6],h[11],h[12],h[13]
    require(width==40 and names<n and sh+n*40<=len(raw),'switch header bounds')
    ss=[struct.unpack_from('<10I',raw,sh+40*j) for j in range(n)]
    def payload(index):
        s=ss[index]
        require(s[4]+s[5]<=len(raw) and s[1]!=8,'switch file bounds')
        return raw[s[4]:s[4]+s[5]]
    strings=payload(names)
    indices={read_name(strings,s[0]):i for i,s in enumerate(ss)}
    require('.rodata' in indices and '.symtab' in indices,'missing switch data or symbols')
    ro,sy=indices['.rodata'],indices['.symtab']
    require(ss[ro][1:3]==(1,2) and ss[sy][1]==2 and ss[sy][9]==16,'read-only data or symbol type')
    st=payload(ss[sy][6])
    symbols=[(read_name(st,a),v,l,k,sec) for a,v,l,k,_,sec in struct.iter_unpack('<IIIBBH',payload(sy))]
    refs={}
    for i,sec in enumerate(ss):
        if sec[7]!=ro or sec[1] not in (4,9):continue
        require(not linked and sec[1]==9 and sec[6]==sy and sec[9]==8,'data REL kind')
        for site,ident in struct.iter_unpack('<II',payload(i)):
            require(ident&255==2 and ident>>8<len(symbols) and site not in refs and
                    not site%4 and site+4<=ss[ro][5],'switch relocation offset or type')
            refs[site]=symbols[ident>>8]
    return payload(ro),ss[ro][3],indices,symbols,refs

def at(raw,offset):
    require(0<=offset<=len(raw)-4 and not offset%4,'switch word')
    return struct.unpack_from('<I',raw,offset)[0]

def audit_object(src,raw,unit,functions,declared):
    data,addr,idx,syms,records_by_pos=records(raw)
    require(not addr and '.text' in idx and len(data)%4==0,'SNC data address')
    entries={};converted=dict(functions)
    tables={s[0]:s for s in syms if s[0].startswith('$LSW_')}
    require(len(tables)==sum(s[0].startswith('$LSW_') for s in syms),'nonunique local table')
    stock_data=src.named['.rodata']
    stock_rel=dict(struct.iter_unpack('<II',src.named['.rel.rodata'].bytes(src.raw)))
    used=set()
    for name,fn in functions.items():
        locals_=[(i,k,t) for i,k,t in fn.refs if t.startswith('$LSW_')]
        if not locals_:continue
        new='cases_'+name
        require(new in declared and name in declared and len(locals_)==2,'table binding')
        (hi,a,label),(lo,b,second)=locals_
        require((a,b)==(5,6) and label==second and label in tables and lo-hi==8,'switch address pair')
        require(at(fn.data,hi)==0x3c010000 and at(fn.data,lo)==0x8c210000,'table lookup')
        reg=at(fn.data,lo-4)>>16&31
        require(at(fn.data,lo-4)==(0x00200821|reg<<16) and at(fn.data,hi-4)==(reg<<16|reg<<11|128),
                'switch scaled index')
        _,pos,count,ty,sec=tables.pop(label)
        require(not (pos|count)%4 and pos+count<=len(data) and count>4 and ty==0 and sec==idx['.rodata'],
                'table symbol extent')
        pc=number(declared[name]);table=number(declared[new])
        if pc==0x088b55e4:
            require((table,count,reg,hi,len(fn.data))==(0x08b7a878,44,9,340,1136),'path key table')
            sub,check,branch,delay=struct.unpack_from('<4I',fn.data,hi-20)
            require(sub==(9<<26|reg<<21|5<<16|65535) and
                    check==(11<<26|5<<21|reg<<16|count//4),'path bytes left')
            require(branch>>16==(4<<10|reg<<5) and hi-8+(branch&65535)*4==988 and
                    delay==(5<<21|reg<<11|37) and at(fn.data,lo+8)==(36<<26|4<<21|5<<16),
                    'path transfer, end and first byte')
        elif pc==0x08aeecf8:
            require((name,table,count,reg,hi,len(fn.data))==
                    ('sessionVehicleAllowed',0x08b84538,424,4,288,492),'model table shape')
            low,lt,high,ge,delta=struct.unpack_from('<5I',fn.data,hi-24)
            first=low&65535
            stop=high&65535
            require(first==171 and stop-first==count//4 and
                    low>>16==high>>16==(10<<10|16<<5|reg),'signed ID comparisons')
            require(lt>>16==(5<<10|reg<<5) and ge>>16==(4<<10|reg<<5)
                    and hi-16+4*(lt&65535)==hi-8+4*(ge&65535)==324,
                    'both bounds must fail to the default')
            require(delta==(9<<26|16<<21|reg<<16|(-first&65535))
                    and at(fn.data,lo+8)==0,'model index and jump delay')
            fail=at(fn.data,324)
            require(fail>>16==4<<10 and 328+(fail&65535)*4==len(fn.data)-16
                    and at(fn.data,328)==(2<<11|37),'default returns zero')
        elif pc==0x08abd1f8:
            require((name,table,count,reg,hi,len(fn.data))==
                    ('dischargeTo',0x08b83068,44,4,60,308),'expression kind dispatch')
            read_kind,subtract,test,branch,delay=struct.unpack_from('<5I',fn.data,hi-24)
            require(read_kind==(35<<26|17<<21|reg<<16) and
                    subtract==(9<<26|reg<<21|5<<16|65535) and
                    test==(11<<26|5<<21|5<<16|count//4),'expression kind bounds')
            require(branch>>16==(4<<10|5<<5) and hi-8+(branch&65535)*4==len(fn.data)-24
                    and delay==(9<<26|reg<<21|reg<<16|65535)
                    and at(fn.data,lo+8)==0,'expression recomputation and default')
        else:
            require(sum(at(fn.data,i)>>21==(11<<5|reg) and (at(fn.data,i)&0xffff)*4==count
                    for i in range(max(0,hi-32),hi,4))==1,'dispatch length')
        if pc==0x0881651c:
            require(lo==216 and reg==17 and table==0x08b745d8 and count==8*4 and
                    struct.unpack_from('<III',fn.data,lo+4)==(0x00118883,0x00200008,0x44846000),
                    'direction octant restore, indirect jump and delay')
        else:
            require(at(fn.data,lo+4)==0x200008,'switch jump')
        original=table-BASE
        local_rel=[i-pos for i in records_by_pos if pos<=i<pos+count]
        native_rel=[i-original for i in stock_rel if original<=i<original+count]
        require(local_rel==native_rel==list(range(0,count,4)),'ELF and PRX row order')
        require(stock_data.rva<=original and original+count<=stock_data.rva+stock_data.size,'original address')
        file=stock_data.file+original-stock_data.rva
        deltas=[]
        for i in range(0,count,4):
            require(records_by_pos.get(pos+i)==('',0,0,3,idx['.text']) and pos+i not in used,
                    'object table location, segment or target')
            used.add(pos+i)
            require(stock_rel.get(original+i)==2,'stock table REL site, type or destination')
            expected=at(src.raw,file+i)
            target=at(data,pos+i)-fn.start
            require(0<=target<len(fn.data) and target%4==0 and target==expected-(pc-BASE),
                    'case displacement does not match stock')
            deltas.append(target)
        converted[name]=replace(fn,refs=tuple((i,k,new if n==label else n) for i,k,n in fn.refs))
        entries[name]=dict(unit=unit,alias=new,symbol=label,pc=pc,address=table,local_offset=pos,
             offsets=deltas,bytes=count,kind=2,original_sha256=sha(src.raw[file:file+count]))
    require(not tables and used==records_by_pos.keys(),'unclaimed table or relocation')
    to_local={}
    for row in entries.values():
        for i in range(0,row['bytes'],4):
            slot=row['address']-BASE+i
            require(slot not in to_local,'duplicate PRX table word')
            to_local[slot]=row['local_offset']+i
    expected=[to_local[rva] for rva in stock_rel if rva in to_local]
    require(list(records_by_pos)==expected,'cross-table object and PRX REL order')
    require(all(i in used or at(data,i)==0 for i in range(0,len(data),4)),'unknown data between tables')
    return converted,entries

def link_tables(src,directory,item,entries):
    base=number(item['base'])
    target=directory/f'link-{base:08x}'
    obj=(target/'cases.o').read_bytes()
    elf=(target/'slice.elf').read_bytes()
    require(sha(obj)==item['table_object'] and sha(elf)==item['elf_sha256'],'table link artifact')
    data,address,indices,syms,fix=records(obj)
    output,start,sections,all_names,remainder=records(elf,True)
    require(not address and not remainder and sha(output)==item['table_payload'],'unresolved linked data')
    first=min(t['address'] for t in entries.values())
    stop=max(t['address']+t['bytes'] for t in entries.values())
    require(len(data)==len(output)==stop-first and start==first+base-BASE,'linked table extent')
    expected=bytearray(b'\xa5'*(stop-first))
    rel=bytearray(expected)
    claimed=set()
    for name,t in entries.items():
        loc=t['address']-first
        length=t['bytes']
        require((t['alias'],loc,length,17,indices['.rodata']) in syms,'table definition')
        require((t['alias'],start+loc,length,17,sections['.rodata']) in all_names,'linked table symbol')
        stock_offset=src.named['.rodata'].file+t['address']-BASE-src.named['.rodata'].rva
        for delta in range(0,length,4):
            index=loc+delta
            require(index not in claimed and fix.get(index)==(name,0,0,16,0),'object case alias, type or callee')
            claimed.add(index)
            # Derive the loaded pointer from the independent PRX, then compare
            # the input addend and both actual LLD products directly.
            value=at(src.raw,stock_offset+delta)
            struct.pack_into('<I',expected,index,value+base)
            struct.pack_into('<I',rel,index,value+BASE-t['pc'])
    require(len(claimed)==item['table_words'] and claimed==fix.keys(),'table count')
    require(data==rel and output==expected,'linked destination or gap filler')
    return len(claimed)

def validate(src,p,summary,entries,symbols):
    require({n[6:] for n in symbols if n.startswith('cases_')}==entries.keys(),'declared table owner')
    require(len(entries)==summary.get('generated_switch_tables',0) and
            sum(t['bytes'] for t in entries.values())==summary.get('generated_switch_bytes',0),'data coverage')
    if not entries:
        require(not (p/'tables.json').exists(),'undeclared tables')
        return
    require(load(p/'tables.json')==entries,'table report differs')
    require({number(item['base']) for item in summary['links']}=={BASE,BASE+0x8000},'missing link')
    for item in summary['links']:link_tables(src,p,item,entries)
