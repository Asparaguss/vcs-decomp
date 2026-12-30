"""Verify clean SNC evidence directly against the US PRX without project imports."""
from collections import Counter
from dataclasses import dataclass, replace
import ast
import json
import hashlib
import struct
import sys
from disc import HERE, DIAG, RESEARCH, Invalid, STOCK_SHA, require, sha
from layout import BASE, layout, relocate, read_name


def load(path):
    return json.loads(path.read_bytes())


def number(x):
    return int(x,16) if isinstance(x,str) else x


@dataclass(frozen=True)
class Body:
    start: int
    data: bytes
    refs: tuple


class Labels:
    """Resolve the object via section indices, not presumed section ordinals."""
    def __init__(self, path, linked=False):
        blob = path.read_bytes()
        self.sha = sha(blob)
        require(blob[:7] == b"\x7fELF\x01\x01\x01" and
                struct.unpack_from("<HH",blob,16) == (2 if linked else 1,8), "object identity")
        pos = int.from_bytes(blob[32:36],"little")
        size,n,ix = struct.unpack_from("<HHH",blob,46)
        require(size == 40 and ix < n and pos+size*n <= len(blob), "object table")
        sections = list(struct.iter_unpack("<10I",blob[pos:pos+n*size]))
        def part(i):
            s = sections[i]
            require(s[4]+s[5] <= len(blob) and s[1]!=8, "object range")
            return blob[s[4]:s[4]+s[5]]
        names = [read_name(part(ix),s[0]) for s in sections]
        require(names.count(".text") == names.count(".symtab") == 1, "object sections")
        text, table = names.index(".text"),names.index(".symtab")
        ts, sy = sections[text], sections[table]
        require(ts[1] == 1 and ts[2]&6 == 6 and sy[1] == 2 and sy[9] == 16, "object types")
        self.text, self.va = part(text), ts[3]
        table_names = part(sy[6])
        symbols = [(read_name(table_names,off),value,length,typ,index)
                   for off,value,length,typ,_,index in struct.iter_unpack("<IIIBBH",part(table))]
        self.absolute = {name:value for name,value,_,_,index in symbols if index == 0xfff1}
        refs = {}
        for i,s in enumerate(sections):
            if s[7] != text or s[1] not in (4,9):
                continue
            require(not linked and s[1] == 9 and s[6] == table and s[9] == 8,"object REL")
            for loc,info in struct.iter_unpack("<II",part(i)):
                require(loc not in refs and not loc%4 and loc+4 <= len(self.text)
                        and info>>8 < len(symbols), "object relocation bounds")
                refs[loc] = (info&255,symbols[info>>8][0])
        self.functions = {}
        for name,value,length,typ,index in symbols:
            if index != text or typ&15 != 2 or not length:
                continue
            start = value-self.va
            end = start+length
            require(name and name not in self.functions and not (start|length)&3
                    and 0 <= start < end <= len(self.text), "object function boundary")
            local = tuple((x-start,*data) for x,data in refs.items() if start <= x < end)
            self.functions[name] = Body(start,self.text[start:end],local)
        self.fixups = refs


class Source:
    def __init__(self):
        self.raw = (DIAG/"vcs_stock.prx").read_bytes()
        require(sha(self.raw) == STOCK_SHA, "reference PRX")
        public = load(HERE/"disc.json")["retail"]["public_header"]
        _,self.seg,self.sec,self.named = layout(self.raw,public)
        self.text = self.named[".text"].bytes(self.raw)
        self.info = dict(struct.iter_unpack("<II", self.named[".rel.text"].bytes(self.raw)))
        meta = self.named[".rodata.sceModuleInfo"].bytes(self.raw)
        self.gp = BASE+self.seg[1].rva+int.from_bytes(meta[32:36],"little")
        require(self.gp == 0x08bb1d60, "module GP")
        self.images = {}
        # Validate the lossless projection used by the verifier. Each original
        # address and word is covered, including the 219 catalogued stubs.
        raw=(HERE/"addresses.json").read_bytes()
        require(sha(raw)=="9754252ff9f9f37979946d9e87de5ac60d9252a80d86bb051c82edc7cd9e1379","catalogue address digest")
        self.ranges=json.loads(raw)
        digest=hashlib.sha256()
        words=self.loaded(BASE)
        for spans in self.ranges.values():
            for begin,end in spans:
                for pc in range(begin,end,4):
                    pos=pc-BASE
                    word=struct.unpack_from("<I",words if pos<len(words) else self.raw,
                                            pos if pos<len(words) else 128+pos)[0]
                    digest.update(struct.pack("<II",pc,word))
        require(digest.hexdigest()=="8d61abaf4868ddc26d775fc9fe5c982a6bafb32baa1e81734154fc3447883f96",
                "catalogue address and loaded word digest")
    def loaded(self, base):
        if base not in self.images:
            self.images[base] = relocate(self.raw,self.seg,self.sec,self.named,base)[0]
        return self.images[base]

    def reference(self, pc):
        spans=self.ranges.get(f"{pc:08x}")
        require(spans and len(spans)==1 and spans[0][0]==pc,"nonlinear or missing entry")
        start,length=pc-BASE,spans[0][1]-pc
        require(0<=start<start+length<=len(self.text),"outside .text")
        return self.text[start:start+length]

    def assemble(self, pc, fn, symbols, load_base=None):
        # Extract the required stock segment from each *actual* PRX record.
        # ELF REL addends must be zero for this reviewed set of SNC inputs.
        out = bytearray(fn.data)
        refs = {i:self.info[pc-BASE+i] for i in range(0,len(out),4) if pc-BASE+i in self.info}
        used, open_high, seen = {}, set(), set()
        for off,kind,name in fn.refs:
            require(off not in seen and not off%4 and 0 <= off <= len(out)-4, "offset")
            seen.add(off)
            require(name and name in symbols, "undeclared symbol")
            target = number(symbols[name])
            value = int.from_bytes(out[off:off+4],"little")
            used[str(off)] = [kind,name,target]
            if kind == 7:
                delta = target-self.gp
                require(off not in refs and -32768 <= delta <= 32767 and value&65535 == 0
                        and (value>>21)&31 == 28, "GP assignment")
                result = value | (delta&65535)
            else:
                require(off in refs and refs[off]&0xffff == kind, "site or relocation type")
                seg = self.seg[refs.pop(off)>>16]
                offset = target-BASE-seg.rva
                require(0 <= offset < seg.memory, "target segment")
                addr = target-BASE+load_base if load_base is not None else offset
                if kind == 4:
                    require(value in (0x08000000,0x0c000000) and not addr%4
                            and seg.flags&1 and offset < 0x36f6ac, "jump opcode or addend")
                    result = value | ((addr>>2)&0x3ffffff)
                elif kind == 5:
                    require(value>>26 == 15 and not value&65535, "upper opcode or addend")
                    open_high.add(name)
                    result = value | (((addr+32768)>>16)&65535)
                elif kind == 6:
                    require(not value&65535 and name in open_high, "low half without symbol pair")
                    open_high.discard(name)
                    result = value | (addr&65535)
                else:
                    require(kind == 2 and value == 0, "unsupported type or addend")
                    result = addr
            out[off:off+4] = result.to_bytes(4,"little")
        require(not refs and not open_high, "missing stock relocation")
        return bytes(out),used

    def evaluate(self, pc, fn, symbols):
        original = self.reference(pc)
        result = dict(stock=len(original),stock_sha256=sha(original),compiled=len(fn.data),
                      compiled_sha256=sha(fn.data),text_identical=original == fn.data,
                      relocations=[list(r) for r in fn.refs],object_identical=False,exact=False)
        if len(original) != len(fn.data):
            return result
        try:
            bound, targets = self.assemble(pc,fn,symbols)
        except Invalid:
            return result
        result.update(bound_sha256=sha(bound),targets=targets,exact=bound == original,
                      object_identical=not fn.refs and bound == original)
        if bound == original:
            for base in (BASE,BASE+0x8000):
                linked = self.assemble(pc,fn,symbols,base)[0]
                verify_body = self.loaded(base)[pc-BASE:pc-BASE+len(bound)]
                require(linked == verify_body, "rebased exact bytes")
        return result


PROFILES = {
    "debug":["-O2","-g"], "gp":["-O2","-g","-G8"], "unscheduled":["-O2","-Xsched=0"],
    "O2":["-O2"], "gp_fcm":["-O2","-g","-G8","-Xfcm=2"],
}


def manifests(p, inputs, write):
    """Keep declarations stable when the primary project adds new units."""
    data = {}
    for path in sorted(HERE.glob("unit-*.json")):
        for key,text in load(path).items():
            if inputs.get(key) == sha(text.encode()):
                data[key] = text
    expected = {k for k in inputs if k.endswith("/unit.json")}
    if set(data) != expected and write:
        root = RESEARCH.parents[1]/"work/vcs/engine/clean"
        for k in expected-data.keys():
            raw = (root/k).read_bytes()
            require(sha(raw) == inputs[k], "source declaration changed")
            data[k] = raw.decode()
        save(HERE/("unit-"+p.name.split("-")[-1]+".json"), data, True)
    require(data and set(data) == expected, "missing source declarations")
    funcs, symbols, profiles, reviewed = {}, {}, {}, set()
    for key,text in data.items():
        unit = json.loads(text)
        prefix = key[4:-len("unit.json")]
        for name,value in unit["functions"].items():
            require(name not in funcs, "duplicate declaration")
            funcs[name] = prefix
        for name,value in [*unit["imports"].items(), *unit["functions"].items()]:
            require(name not in symbols or symbols[name] == value, "ambiguous symbol")
            symbols[name] = value
        for file, profile in unit["profiles"].items():
            profiles[prefix+file] = profile
        reviewed.update(unit["symbolic_review"])
    return funcs,symbols,profiles,reviewed


def inside(p, filename):
    path = (p/filename).resolve()
    require(path.is_relative_to(p.resolve()), "unexpected evidence path")
    return path


def check_links(src,p,summary,exact,declared):
    seen = set()
    total = sum(len(v[1].data) for v in exact.values())
    end = max(pc-BASE+len(fn.data) for pc,fn in exact.values())
    raw_image = bytearray(b"\xa5"*end)
    refs = {}
    for pc, fn in exact.values():
        start = pc-BASE
        raw_image[start:start+len(fn.data)] = fn.data
        refs.update({start+i:(t,n) for i,t,n in fn.refs})
    for item in summary["links"]:
        base = number(item["base"])
        require(base not in seen and base in (BASE,BASE+0x8000), "link address")
        seen.add(base)
        folder = p / f"link-{base:08x}"
        obj, elf = Labels(folder/"slice.o"), Labels(folder/"slice.elf",True)
        require(item["input_sha256"] == obj.sha and item["elf_sha256"] == elf.sha
                and item["text_sha256"] == sha(elf.text), "link pin")
        require(obj.fixups == refs and obj.text == raw_image, "link input")
        require(elf.va == base and len(elf.text) == end and set(elf.functions) == set(obj.functions)
                == set(exact), "link population")
        require(item["functions"] == len(exact) and item["words_compared"]*4 == total
                and item["unmapped_fill"] == "a5" and not item["used_original_fallback"]
                and not item["complete_image"], "link scope")
        require(elf.absolute.get("_gp") == src.gp+base-BASE, "link GP")
        for name, addr in elf.absolute.items():
            if name != "_gp":
                require(addr == number(declared[name])+base-BASE,"linked import")
        linked = raw_image.copy()
        for name,(pc,fn) in exact.items():
            start,length = pc-BASE,len(fn.data)
            assembled = src.loaded(base)[start:start+length]
            require(obj.functions[name] == replace(fn,start=start)
                    and elf.functions[name] == Body(start,assembled,()), "link symbol")
            linked[start:start+length] = assembled
        require(elf.text == linked, "linked body or unmapped fill")
    require(len(seen) == 2, "second link absent")
    return sorted(f"{i:08x}" for i in seen)


def validate_rows(src, p, write=False):
    required = ("functions","objects","symbols","inputs","summary")
    metadata = {k:load(p/(k+".json")) for k in required}
    rows, objects, declarations, inputs, summary = (metadata[k] for k in required)
    pins = {k:sha((p/(k+".json")).read_bytes()) for k in required}
    raw_hash = {}
    if (p/"raw-hashes.json").exists():
        raw_hash = load(p/"raw-hashes.json")
        pins["raw-hashes"] = sha((p/"raw-hashes.json").read_bytes())
    funcs,symbols,profiles,reviewed = manifests(p,inputs["sources"],write)
    require(symbols == declarations and set(objects) == set(profiles), "config disagreement")
    bodies = {}
    for key,meta in objects.items():
        require(profiles[key] == meta["profile"] and PROFILES.get(meta["profile"]) == meta["flags"],
                "profile flags")
        obj = Labels(inside(p,meta["object"]))
        require(obj.sha == raw_hash.get(meta["object"],meta.get("sha256")), "object pin")
        bodies[key] = obj.functions
    seen,addresses,exact = set(),set(),{}
    relocations = Counter()
    raw = symbolic = 0
    verified = {}
    for row in rows:
        pc,name,unit = number(row["pc"]),row["name"],row["unit"]
        require(name not in seen and unit.startswith(funcs[name]) and number(symbols[name]) == pc
                and row["profile"] == profiles[unit] and row["object"] == objects[unit]["object"],
                "row identity "+name)
        seen.add(name)
        fn = bodies[unit][name]
        result = src.evaluate(pc,fn,symbols)
        require(all(row.get(k) == v for k,v in result.items())
                and row.get("targets") == result.get("targets")
                and row.get("bound_sha256") == result.get("bound_sha256"), "row result "+name)
        require(row["symbolic"] == (result["exact"] and name in reviewed), "symbolic flag")
        owned = range(pc,pc+result["stock"],4)
        require(not addresses.intersection(owned), "overlapping stock bodies")
        addresses.update(owned)
        verified[row["pc"]] = [name,result["stock"],result["compiled"],result["exact"],
                               result["object_identical"]]
        if result["exact"]:
            exact[name] = pc,fn
            raw += len(fn.data)*result["object_identical"]
            symbolic += len(fn.data)*row["symbolic"]
            relocations.update(str(t) for _,t,_ in fn.refs)
    require(seen == set(funcs), "omitted declaration")
    linked = check_links(src,p,summary,exact,symbols)
    size = sum(len(fn.data) for _,fn in exact.values())
    table = summary["coverage"]["all"]
    require(len(exact) == table["exact_entries"] and size == table["matched_bytes"] == table["m1_bytes"]
            and raw == table["raw_object_bytes"] and size-raw == table["requires_binding_bytes"]
            and symbolic == table["m2_bytes"] and table["physical_bytes"] == 3602092
            and table["unmatched_bytes"] == 3602092-size, "coverage")
    return dict(build=p.name,pins=pins,objects=len(objects),attempts=len(rows),exact=len(exact),
                bytes=size,raw=raw,bound=size-raw,exact_fixups=dict(relocations),linked=linked,
                columns=["name","stock","compiled","exact","object_identical"],rows=verified)


def save(path, result, write):
    if write and not path.exists():
        with path.open("x", encoding="utf-8", newline="\n") as out:
            json.dump(result,out,indent=2)
            out.write("\n")
    require(load(path) == result, "independent report changed "+path.name)


def trials(src):
    p = HERE.parent/"memory/run-9"
    require(sha((p/"results.json").read_bytes()) ==
            "6b9f1737585e8f4c696766d9f279ed9aa45e9603f4642ed62f107d032a6d703a","memory trial")
    checked, examples = {}, {}
    for level,record in load(p/"results.json")["profiles"].items():
        objects = {k:Labels(p/level/k) for k in record["objects"]}
        require(all(o.sha == record["objects"][k] for k,o in objects.items()), "trial object")
        symbols = {k:number(v["address"]) for k,v in record["symbols"].items()}
        symbols.update(defaultReclaim=0x08abf348,fillBytes=0x08b5814c,mainHeap=0x08bc6500,
                       initPartition=0x08abe3e4,chainPages=0x08aa70f8,spanMarker=0x08abfc04)
        matched = []
        for name,row in record["symbols"].items():
            fn = objects[row["object"]].functions[name]
            result = src.evaluate(symbols[name],fn,symbols)
            require(result["exact"] == row["exact"] and row["bytes"] == result["stock"]
                    and row["compiled"] == result["compiled"], "trial memory comparison")
            if result["exact"]:
                examples[name] = (symbols[name],fn,symbols)
                matched.append(name)
        checked["memory-"+level] = dict(total=len(record["symbols"]),matched=matched)
    p = HERE.parent/"collision/trial06"
    require(sha((p/"collision_diff.py").read_bytes()) ==
            "7b087a07d5d4121ed1a354084a0575d22a47df8001c1f6599fc5b42700c49361" and
            sha((p/"build.json").read_bytes()) ==
            "cf188d6b2e92b2a7a55ba72f7f0aa0db73a54f5e623bd7c905e5fecfaeb150a2","collision trial")
    # Read the literal address declarations. Do not execute or import the legacy module.
    spec = {n.targets[0].id:ast.literal_eval(n.value)
            for n in ast.parse((p/"collision_diff.py").read_bytes()).body if isinstance(n,ast.Assign)}
    symbols = {k:v[0] for k,v in spec["LABELS"].items()}
    symbols.update({v:k for k,v in spec["SERVICES"].items()})
    symbols.update({k:v+src.gp for k,v in spec["GP"].items()})
    symbols.update({n:v for _,_,_,v,n in spec["GLOBALS"]["releaseCollisionBank"]})
    for level,meta in load(p/"build.json").items():
        obj = Labels(p/(level+".o"))
        require(obj.sha == meta["sha256"], "trial collision object")
        matched = []
        for name,(pc,size) in spec["LABELS"].items():
            fn = obj.functions[name]
            result = src.evaluate(pc,fn,symbols)
            require(result["stock"] == size, "collision extent")
            if result["exact"]:
                examples[name] = (pc,fn,symbols)
                matched.append(name)
        checked["collision-"+level] = dict(total=len(spec["LABELS"]),matched=matched)
    failures = []
    def reject(title,name,change):
        pc,fn,symbols = examples[name]
        candidate, declared = change(fn,dict(symbols))
        require(not src.evaluate(pc,candidate,declared)["exact"], "accepted corruption "+title)
        failures.append(title)
    def target(key, delta):
        return lambda f,s: (f,{**s,key:s[key]+delta})
    def byte(at):
        return lambda f,s: (replace(f,data=f.data[:at]+bytes([f.data[at]^1])+f.data[at+1:]),s)
    def refs(func):
        return lambda f,s: (replace(f,refs=func(f.refs)),s)
    reject("instruction bit","detachSpan",byte(0))
    reject("truncated body","insertSpan",lambda f,s:(replace(f,data=f.data[:-4]),s))
    reject("wrong JAL target","largestSpace",target("rightmostBlock",4))
    reject("JAL addend","largestSpace",byte(20))
    reject("wrong HI+LO symbol","setFallback",target("defaultReclaim",4))
    reject("missing HI","setFallback",refs(lambda a:a[1:]))
    reject("missing LO","setFallback",refs(lambda a:a[:1]))
    reject("reversed pairing","setFallback",refs(lambda a:a[::-1]))
    reject("duplicate offset","setFallback",refs(lambda a:a+a[:1]))
    reject("missing GP","bindCollisionPool",refs(lambda a:a[1:]))
    reject("GP addend","bindCollisionPool",byte(0))
    reject("GP target","bindCollisionPool",target("collisionPool",4))
    reject("GP out of range","bindCollisionPool",target("collisionPool",-65536))
    reject("segment substitution","initMain",target("mainHeap",-0x3a5d70))
    reject("late collision pair","releaseCollisionBank",target("collisionHeap",4))
    reject("unresolved import","releaseCollisionBank",lambda f,s:(f,{k:v for k,v in s.items() if k!="clearShapes"}))
    return dict(trial_profiles=checked,negative_controls=failures)


def main():
    args = sys.argv[1:]
    write = "--write" in args
    requested = [int(a) for a in args if a != "--write"] or sorted(
        int(p.stem.split("-")[1]) for p in HERE.glob("build-*.json"))
    require(requested, "supply one or more build numbers")
    src = Source()
    try:
        controls = trials(src)
        save(HERE/"trials.json",controls,write)
        print(len(controls["negative_controls"]), "rejected corruptions")
        for num in requested:
            p = HERE.parent/f"build-{num:04d}"
            result = validate_rows(src,p,write)
            save(HERE/(p.name+".json"),result,write)
            print(p.name, result["attempts"],"attempts",result["exact"],"exact",
                  result["raw"],"raw bytes",result["bound"],"bound bytes",result["linked"])
    finally:
        src.images.clear()


if __name__ == "__main__":
    main()
