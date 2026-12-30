"""Independent file and load-image accounting for the archived US module."""
from collections import Counter
from dataclasses import dataclass
import struct
from disc import require, sha


BASE = 0x08804000
PRX_REL = 0x700000a0
TEXT_SHA = "6562307001059c79be162ad6b17c5710dea01a76e585091714298dcf873341b5"
CORE_SHA = "fee2e86c7fe457ab6da463d9fdc16f156a0900adcdaa2fd260206c11907c5d65"


@dataclass(frozen=True)
class Section:
    ident: int
    kind: int
    flags: int
    rva: int
    file: int
    size: int
    link: int
    target: int
    align: int
    stride: int

    def bytes(self, buf):
        require(self.kind != 8 and self.file+self.size <= len(buf), "section file bounds")
        return buf[self.file:self.file+self.size]


@dataclass(frozen=True)
class Segment:
    kind: int
    file: int
    rva: int
    physical: int
    size: int
    memory: int
    flags: int
    alignment: int


def partition(start, stop, ranges):
    """Partition a half-open interval. Any overlap or invalid boundary fails."""
    cursor, gaps = start, []
    for lo, hi in sorted(ranges):
        require(cursor <= lo < hi <= stop, "intersecting or out-of-range intervals")
        if cursor < lo:
            gaps.append((cursor,lo))
        cursor = hi
    if cursor < stop:
        gaps.append((cursor,stop))
    return gaps


def read_name(table, index):
    require(0 <= index < len(table) and b"\0" in table[index:], "name index")
    return table[index:table.index(b"\0",index)].decode("ascii")


def imports(blob, named):
    stubs = {name:s for name,s in named.items() if name.startswith(".sceStub.text.")}
    nids, resident = named[".rodata.sceNid"], named[".rodata.sceResident"]
    libs, used = {}, []
    for rec in struct.iter_unpack("<IHHBBHII", named[".lib.stub"].bytes(blob)):
        addr, _, _, length, variables, n, ids, code = rec
        lib = read_name(resident.bytes(blob),addr-resident.rva)
        name = ".sceStub.text."+lib
        require(length == 5 and not variables and n and name in stubs, "stub record")
        s = stubs.pop(name)
        require(code == s.rva and s.size == n*8 and s.flags == 6 and
                s.bytes(blob) == struct.pack("<II",0x03e00008,0)*n, "stub address or body")
        used.append((ids,ids+4*n))
        libs[lib] = n
    require(not stubs and not partition(nids.rva,nids.rva+nids.size,used), "import coverage")
    return libs


def layout(blob, public):
    require(blob[:7] == b"\x7fELF\x01\x01\x01", "ELF class or order")
    kind, arch, version, entry, ptab, stab, flags = struct.unpack_from("<HH5I",blob,16)
    eh, ps, np, ss, ns, tab = struct.unpack_from("<6H",blob,40)
    require((kind,arch,version) == (0xffa0,8,1) and (eh,ps,np,ss,ns,tab) == (52,32,2,40,62,61),
            "unexpected module structure")
    stop = stab+ns*ss
    require(stop == public["elf_bytes"] and len(blob) == public["container_bytes"]
            and ptab+ps*np <= stab < stop <= len(blob), "ELF extent")
    seg = [Segment(*s) for s in struct.iter_unpack("<8I",blob[ptab:ptab+ps*np])]
    sec = [Section(*s) for s in struct.iter_unpack("<10I",blob[stab:stop])]
    tables = [(0,eh),(ptab,ptab+ps*np),(stab,stop)]
    strings = sec[tab].bytes(blob)
    require(sec[tab].kind == 3 and sec[0] == Section(*([0]*10)), "section anchors")
    names = [read_name(strings,s.ident) for s in sec]
    named = dict(zip(names,sec))
    require(len(named) == ns and names[tab] == ".shstrtab", "section names")
    require(public["entry"] == entry and public["segments"] == len(seg)
            and public["addresses"] == [s.rva for s in seg]
            and public["memory_sizes"] == [s.memory for s in seg]
            and public["alignment"] == [s.alignment for s in seg]
            and public["zero_fill"] == sum(s.memory-s.size for s in seg), "retail layout")
    module = named[".rodata.sceModuleInfo"]
    require(public["module_info_file"] == seg[0].physical == module.file
            and read_name(module.bytes(blob),4) == public["module"] == "GTA3", "module identity")
    for p in seg:
        require(p.kind == 1 and p.size <= p.memory and p.file+p.size <= stop
                and p.alignment == 16 and (p.file-p.rva)%p.alignment == 0, "load segment")
    files = partition(0,stop,[(p.file,p.file+p.size) for p in seg])
    memory = partition(0,max(p.rva+p.memory for p in seg),[(p.rva,p.rva+p.memory) for p in seg])
    require(len(files) == 3 and memory == [(0x3a5d6c,0x3a5d70)], "load segmentation")
    loaded, records = [[],[]], []
    totals = Counter(elf_and_tables=sum(b-a for a,b in tables))
    for i, s in enumerate(sec[1:],1):
        require(s.align and not s.align & (s.align-1) and s.file%s.align == s.rva%s.align == 0,
                "section alignment")
        file_backed = s.kind != 8
        item = dict(index=i, name=names[i], type=s.kind, flags=s.flags, bytes=s.size)
        if file_backed:
            item.update(file=s.file, sha256=sha(s.bytes(blob)))
            tables.append((s.file,s.file+s.size))
        if s.flags & 2:
            require(s.kind in (1,8), "load type")
            owners = [j for j,p in enumerate(seg) if p.rva <= s.rva and s.rva+s.size <= p.rva+p.memory]
            require(len(owners) == 1, "section segment owner")
            j = owners[0]
            p = seg[j]
            if file_backed:
                require(s.file-p.file == s.rva-p.rva and s.file+s.size <= p.file+p.size,
                        "load file mapping")
            else:
                require(s.rva >= p.rva+p.size, "zero fill over initialized data")
            item.update(segment=j,rva=s.rva)
            loaded[j].append((s.rva,s.rva+s.size))
            if s.flags & 4:
                require(s.kind == 1 and p.flags & 1 and not s.size%4, "non-code section")
                require(names[i] == ".text" or names[i].startswith(".sceStub.text."), "unknown code")
                category = "text" if names[i] == ".text" else "import_stubs"
            else:
                category = "initialized_data" if file_backed else "nobits"
        else:
            require(s.kind == PRX_REL or i == tab, "unknown metadata")
            category = "relocations" if s.kind == PRX_REL else "section_names"
        item["category"] = category
        totals[category] += s.size
        records.append(item)
    gaps = partition(0,stop,tables)
    require(all(not any(blob[a:b]) for a,b in gaps), "nonzero inter-section bytes")
    totals["unassigned_zero"] = sum(b-a for a,b in gaps)
    totals["unclassified_tail"] = len(blob)-stop
    require(sum(totals.values())-totals["nobits"] == len(blob), "file partition")
    loads = []
    for j,p in enumerate(seg):
        spaces = partition(p.rva,p.rva+p.memory,loaded[j])
        loads.append(dict(index=j, file=p.file, rva=p.rva, flags=p.flags, initialized=p.size,
                          memory=p.memory, zero_fill=p.memory-p.size, uncovered_rva=spaces))
    text = named[".text"]
    require(text.rva == 0 and text.file == 128 and text.size == 3600156
            and not entry%4 and entry < text.size, "text boundary")
    libs = imports(blob,named)
    require(sum(libs.values())*8 == totals["import_stubs"] and len(libs) == 26, "import count")
    require(sha(text.bytes(blob)) == TEXT_SHA and sha(blob[:stop]) == CORE_SHA, "core hash")
    evidence = dict(elf_type=kind,architecture=arch,flags=flags,entry_rva=entry,entry_pc=BASE+entry,
                    file_bytes=len(blob),elf_bytes=stop,elf_sha256=CORE_SHA,stock_sha256=sha(blob),
                    sections=records,null_section=0,file_gaps=gaps,segments=loads,
                    intersegment_rva_gaps=memory,totals=dict(totals),import_counts=libs,
                    opaque_tail=dict(file=stop,bytes=len(blob)-stop,nonzero=sum(map(bool,blob[stop:])),
                                     sha256=sha(blob[stop:])),overlap_bytes=0)
    return evidence,seg,sec,named


def relocate(blob, seg, sec, named, load_base=BASE):
    """Validate all relocation locations and materialize only the private text copy."""
    text = named[".text"]
    image = bytearray(text.bytes(blob))
    types, fields, seen = Counter(), {}, set()
    groups = Counter()
    for s in sec:
        if s.kind != PRX_REL:
            continue
        require(s.stride == 8 and not s.size%8 and 0 < s.target < len(sec), "relocation table")
        target = sec[s.target]
        pending = []
        for at, info in struct.iter_unpack("<II",s.bytes(blob)):
            typ, src, dest = info&255, (info>>8)&255, info>>16
            require(src < len(seg) and dest < len(seg) and typ in (2,4,5,6), "relocation profile")
            types[str(typ)] += 1
            source = seg[src]
            rva = source.rva+at
            require(not rva%4 and at+4 <= source.size and target.rva <= rva <= target.rva+target.size-4,
                    "relocation outside target")
            require(rva not in seen, "duplicate relocation")
            seen.add(rva)
            word = int.from_bytes(blob[source.file+at:source.file+at+4],"little")
            if typ == 2:
                require(word < seg[dest].memory, "absolute pointer outside target segment")
            if target != text:
                require(typ == 2, "non-text relocation")
                continue
            fields[rva] = typ
            bias = load_base+seg[dest].rva
            if typ == 2:
                result = word+bias
            elif typ == 4:
                off = (word&0x3ffffff)*4
                require(word>>26 in (2,3) and off < 0x36f6ac and dest == 0, "jump relocation")
                result = (word & 0xfc000000) | ((bias+off)>>2)
            elif typ == 5:
                require(word>>26 == 15, "HI16 opcode")
                pending.append((rva,word,dest))
                continue
            else:
                low = int.from_bytes(image[rva:rva+2],"little",signed=True)
                groups[str(len(pending))] += 1
                for pos, upper, segment in pending:
                    require(segment == dest, "HI16 target segment")
                    address = ((upper&65535)<<16) + low + bias
                    image[pos:pos+2] = (((address+32768)>>16)&65535).to_bytes(2,"little")
                pending.clear()
                result = (word & 0xffff0000) | ((low+bias)&65535)
            image[rva:rva+4] = result.to_bytes(4,"little")
        require(not pending, "unresolved HI16")
    return image, fields, dict(total=len(seen),types=dict(types),text=len(fields),
                              preceding_hi_count_per_lo=dict(groups),relocated_text_sha256=sha(image))
