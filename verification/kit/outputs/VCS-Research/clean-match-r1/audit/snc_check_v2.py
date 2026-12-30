"""Second independent US SNC check. Retain the pinned v1 reader, links and controls."""
import ast
from collections import Counter
import csv
from dataclasses import replace
import json
import sys
from disc import HERE, RESEARCH, Invalid, require, sha
from layout import BASE
import snc_check as old
import switch_check
import shared_script
import label_calls
import queue_flow
import display_arrays
import lighting
import grid_display
import alpha_cursor
import sprite_pairs
from snc_check import load, number, Labels, save, inside, check_links

PROFILES = {
    **old.PROFILES,
    "single":["-O2","-Xretpts=1"],
    "gp16_sched0":["-O2","-g","-G16","-Xsched=0"],
    "stream_constp1":["-O2","-g","-G8","-Xsched=1","-Xconstp=1"],
    "gp_alias1":["-O2","-g","-G8","-Xalias=1"],
    "gp_mopt2":["-O2","-g","-G8","-Xmopt=2"],
    "gp_mopt1":["-O2","-g","-G8","-Xmopt=1","-Xfcm=0"],
    "gp_alias0":["-O2","-g","-G8","-Xalias=0"],
    "gp_copyp1":["-O2","-g","-G8","-Xcopyp=1"],
    "mo_nosourcedebug1":["-O2","-g","-G8","-Xnosourcedebug=1","-Xmopt=2"],
    "ns_sched1":["-O2","-g","-G8","-Xsched=1","-Xnosourcedebug=1"],
    "gp_nosourcedebug1":["-O2","-g","-G8","-Xnosourcedebug=1"],
    "gp16":["-O2","-g","-G16"],
    "gp_nog":["-O2","-G8"],
    "gp_constp0":["-O2","-g","-G8","-Xconstp=0"],
    "gp_unscheduled":["-O2","-g","-G8","-Xsched=0"],
    "mopt2":["-O2","-g","-Xmopt=2"],
    "stream16":["-O2","-g","-G16","-Xsched=1"],
    "stream":["-O2","-g","-G8","-Xsched=1"],
    "stream_alias":["-O2","-g","-G8","-Xsched=1","-Xalias=0"],
}

INDEX_SHA = "50f539894fd496b3ff8868021303f0a8cc256301ce32786b686a861370e246f0"
HELPER_SHA = "113b4324170b83295e0b74da6b9882f56a9436e20ebc00f499fd3590882dc033"
ARCHIVE = 0x08809b44
START = 0x08ba9e78


def key(category,text,info,a,b):
    # Raw bytes and all relative PRX records. Include source and target segments.
    return (category,text[a:b],tuple((i-a,info[i]) for i in range(a,b,4) if i in info))


class Source(old.Source):
    def __init__(self):
        require(sha((HERE/"snc_check.py").read_bytes()) == HELPER_SHA, "v1 changed")
        super().__init__()
        self.sequence={site:index for index,site in enumerate(self.info)}
        index = (HERE.parent/"reference/functions.csv").read_bytes()
        require(sha(index) == INDEX_SHA, "frozen denominator")
        self.registry = {}
        self.totals = {}
        keys = {}
        physical = []
        for entry in csv.DictReader(index.decode().splitlines()):
            pc, cat, n = number(entry["pc"]),entry["category"],int(entry["bytes"])
            require(pc not in self.registry and cat in ("unknown","library","support","game"),
                    "duplicate or unknown class")
            spans = [tuple(number(v) for v in x.split("-")) for x in entry["ranges"].split()]
            require(all(a < b and not (a|b)&3 for a,b in spans)
                    and sum(b-a for a,b in spans) == n, "range lengths")
            physical.extend(spans)
            linear = spans == [(pc,pc+n)]
            require(linear == (entry["contiguous_from_entry"] == "True"), "range shape")
            comparable = linear and entry["section"] == ".text"
            if comparable:
                require(BASE <= pc < pc+n <= BASE+len(self.text), "physical text bounds")
                fingerprint = key(cat,self.text,self.info,pc-BASE,pc-BASE+n)
            else:
                # A split body or NID-bound import owns its physical identity.
                fingerprint = (cat,pc)
            canonical = keys.setdefault(fingerprint,pc)
            require(number(entry["canonical"]) == canonical, "canonical "+entry["pc"])
            self.registry[pc] = (cat,n,canonical,comparable)
            totals = self.totals.setdefault(cat, Counter())
            totals.update(physical_bytes=n, mapped_entries=1, distinct_mapped_bytes=n*(canonical==pc))
        cursor = BASE
        self.unassigned = 0
        for a,b in sorted(physical):
            require(cursor <= a, "physical overlap")
            self.unassigned += a-cursor
            cursor = b
        require(cursor == BASE+3602092 and len(self.registry)==10278 and self.unassigned==15836,
                "denominator")

    def assemble(self, pc, fn, symbols, load_base=None):
        serial=[self.sequence.get(pc-BASE+i,-1) for i,t,_ in fn.refs if t!=7]
        require(-1 not in serial and serial==sorted(set(serial)),'emitted REL order')
        if pc in display_arrays.ROOTS:
            return display_arrays.certify(self,pc,fn,symbols,load_base,super().assemble)
        if pc in lighting.ENTRIES:
            return lighting.verify(self,pc,fn,symbols,load_base,super().assemble)
        if pc==0x08890838:
            owner='previousCameraTime'
            field=number(symbols.get(owner))
            section=self.named['.sbss']
            require(number(symbols.get('showCameraBuffer'))==pc and len(fn.data)==39*4
                    and field==0x08bb34e0 and field%8==0 and field-BASE-section.rva==96
                    and section.size>=104,'camera timestamp in small BSS')
            sites=[(0x08890860,35,5,1),(0x08890864,35,4,0),(0x0889087c,43,3,1),(0x08890884,43,2,0)]
            require([(pc+off,t) for off,t,n in fn.refs if n==owner]==[(a,7) for a,_,_,_ in sites],
                    'four clock accesses in order')
            patched=bytearray(fn.data)
            resolved={}
            for site,opcode,rt,half in sites:
                i=site-pc
                ins=int.from_bytes(fn.data[i:i+4],'little')
                require(site-BASE not in self.info and (ins>>21,ins>>16&31,ins&65535)==
                        (opcode*32+28,rt,half*4),'camera load or store part')
                addr=field+4*half
                disp=addr-self.gp
                require(-32768<=disp<32768,'signed camera displacement')
                patched[i:i+2]=disp.to_bytes(2,'little',signed=True)
                resolved[str(i)]=[7,owner,addr]
            remaining=tuple(r for r in fn.refs if r[2]!=owner)
            image,targets=super().assemble(pc,replace(fn,data=bytes(patched),refs=remaining),symbols,load_base)
            require(not resolved.keys()&targets.keys(),'duplicate camera relocation')
            targets.update(resolved)
            return image,targets
        if pc==0x0881e094:
            # Resolve the original ELF high words independently. The unmodified
            # v1 checker still handles the JAL and verifies the PRX site and segment.
            pairs=[('weaponBit',0x08baa5d8,8,7,1),('weaponFilter',0x08baa5e0,44,5,4095)]
            fixed=[(36,4,'__ashldi3')]
            expected=sorted(fixed+[(off+d,7,n) for n,addr,off,rt,value in pairs for d in (0,4)])
            require(list(fn.refs)==expected and len(fn.data)==80
                    and number(symbols.get('__ashldi3'))==0x08b60e84,'weapon mask REL schedule')
            section=self.named['.sdata']
            data=bytearray(fn.data)
            used={}
            for n,addr,off,rt,value in pairs:
                pos=addr-BASE-section.rva
                require(number(symbols.get(n))==addr and pos>=0 and
                        section.bytes(self.raw)[pos:pos+8]==value.to_bytes(8,'little'),'mask owner and data')
                for d in (0,4):
                    i=off+d
                    ins=int.from_bytes(fn.data[i:i+4],'little')
                    hi=4-d
                    require((ins>>26,ins>>21&31,ins>>16&31,ins&65535)==(35,28,rt-d//4,hi)
                            and pc-BASE+i not in self.info,'mask halves')
                    signed=addr+hi-self.gp
                    require(-32768<=signed<32768,'mask range')
                    data[i:i+2]=signed.to_bytes(2,'little',signed=True)
                    used[str(i)]=[7,n,addr+hi]
            image,targets=super().assemble(pc,replace(fn,data=bytes(data),refs=tuple(fixed)),symbols,load_base)
            targets.update(used)
            return image,targets
        if pc==grid_display.OWNER:
            return grid_display.assemble(self,pc,fn,symbols,load_base)
        if pc==alpha_cursor.OWNER:
            return alpha_cursor.assemble(self,pc,fn,symbols,load_base)
        if pc in sprite_pairs.KINDS:
            return sprite_pairs.assemble(self,pc,fn,symbols,load_base)
        if pc==0x08ad6158:
            # Run the index through each legal table entry, then apply only
            # the signed table displacement. Keep the emitted rs field.
            off=0x08ad623c-pc
            want=[(0x08ad622c,7,"collisionArea",0x08bb3b44),
                  (0x08ad6238,4,"displayArea",0x08935aa4),
                  (0x08ad623c,7,"areaNames",0x08bb1b54)]
            actual=[(pc+i,k,n,number(symbols[n])) for i,k,n in fn.refs
                    if off-16<=i<=off and n in symbols]
            require(actual==want and len(fn.data)==388 and
                    sum(off-16<=i<=off for i,k,n in fn.refs)==3,"area table site")
            seq=[int.from_bytes(fn.data[i:i+4],"little") for i in range(off-16,off+4,4)]
            load,scale,add,call,fetch=seq
            require(load==(35<<26|28<<21|4<<16) and call==3<<26
                    and fetch==(35<<26|4<<21|4<<16),"area table load and call")
            require(scale==(4<<16|4<<11|2<<6) and add==(28<<21|4<<16|4<<11|33),
                    "area table index expression")
            shift=0 if load_base is None else load_base-BASE
            disp=number(symbols["areaNames"])-self.gp
            require(-32768<=disp<32768 and pc-BASE+off not in self.info,"area table range")
            for index in range(4):
                a0=(self.gp+shift)+((index<<(scale>>6&31))&0xffffffff)
                require(a0+disp==0x08bb1b54+shift+index*4,"area table target")
            data=fn.data[:off]+(fetch|(disp&65535)).to_bytes(4,"little")+fn.data[off+4:]
            image,targets=super().assemble(pc,replace(fn,data=data,refs=tuple(
                    r for r in fn.refs if r[0]!=off)),symbols,load_base)
            targets[str(off)]=[7,"areaNames",number(symbols["areaNames"])]
            return image,targets
        if pc in label_calls.POST:
            return label_calls.assemble(self,pc,fn,symbols,load_base)
        if pc in queue_flow.OWNERS:
            return queue_flow.assemble(self,pc,fn,symbols,load_base)
        if shared_script.applies(fn):
            return shared_script.shared(self,pc,fn,symbols,load_base)
        # v1 independently enforces zero addends everywhere. Normalize only the upper
        # word load of this specific 64-bit object, preserving its second low word use.
        if pc != ARCHIVE:
            return super().assemble(pc,fn,symbols,load_base)
        require((0x190,7,"archiveStart") in fn.refs and (0x194,7,"archiveStart") in fn.refs
                and number(symbols.get("archiveStart")) == START
                and fn.data[0x190:0x198] == bytes.fromhex("0400958f0000948f"),
                "archiveStart load pair")
        marker = "$v2.owned.upper"
        require(marker not in symbols and all(n != marker for _,_,n in fn.refs), "alias collision")
        refs = tuple((i,t,marker if i==0x190 else n) for i,t,n in fn.refs)
        reduced = replace(fn,refs=refs,data=fn.data[:0x190]+b"\x00"+fn.data[0x191:])
        image,targets = super().assemble(pc,reduced,{**symbols,marker:START+4},load_base)
        targets[str(0x190)][1] = "archiveStart"
        return image,targets


def coverage(src,rows):
    totals = {cat:dict(v, exact_entries=0,symbolic_entries=0,raw_object_bytes=0,
                      requires_binding_bytes=0,matched_bytes=0,m1_bytes=0,m2_bytes=0,
                      unmatched_bytes=v["physical_bytes"]) for cat,v in src.totals.items()}
    distinct = [set(),set()]
    for row in rows:
        pc = number(row["pc"])
        cat,size,canon,linear = src.registry[pc]
        require(linear and row["category"] == cat and number(row["canonical"]) == canon
                and row["stock"] == size, "frozen stock entry "+row["pc"])
        if not row["exact"]:
            continue
        table = totals[cat]
        table["exact_entries"] += 1
        table["symbolic_entries"] += int(row["symbolic"])
        table["raw_object_bytes" if row["object_identical"] else "requires_binding_bytes"] += size
        table["matched_bytes"] += size
        table["unmatched_bytes"] -= size
        ident = key(cat,src.text,src.info,pc-BASE,pc-BASE+size)
        for level,eligible in enumerate((True,row["symbolic"])):
            if eligible and ident not in distinct[level]:
                distinct[level].add(ident)
                table[f"m{level+1}_bytes"] += size
    totals["all"] = {k:sum(t[k] for t in totals.values()) for k in next(iter(totals.values()))}
    for column in ("physical_bytes","unmatched_bytes"):
        totals["all"][column] += src.unassigned
    return totals


def manifests(p, inputs, write):
    """Keep declarations stable when the primary project adds new units."""
    data = {}
    for path in sorted([*HERE.glob("unit-*.json"),*HERE.glob("v2-unit-*.json")]):
        for key,text in load(path).items():
            if inputs.get(key) == sha(text.encode()):
                data[key] = text
    expected = {k for k in inputs if k.endswith("/unit.json")}
    if set(data) != expected:
        snapshot = HERE.parent/"source-snapshots"/p.name
        current = RESEARCH.parents[1]/"work/vcs/engine/clean"
        for k in sorted(expected-data.keys()):
            for root in (snapshot,current):
                path = inside(root,k)
                if path.is_file():
                    raw = path.read_bytes()
                    if sha(raw) == inputs[k]:
                        data[k] = raw.decode()
                        break
            require(k in data, "source declaration changed "+k)
        if write:
            save(HERE/("v2-unit-"+p.name.split("-")[-1]+".json"),data,True)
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
    switches = {}
    for key,meta in objects.items():
        require(profiles[key] == meta["profile"] and PROFILES.get(meta["profile"]) == meta["flags"],
                "profile flags")
        obj = Labels(inside(p,meta["object"]))
        require(obj.sha == raw_hash.get(meta["object"],meta.get("sha256")), "object pin")
        bodies[key] = obj.functions
        if any(t.startswith('$LSW_') for k,t in obj.fixups.values()):
            data = inside(p,meta['object']).read_bytes()
            require(sha(data)==obj.sha,'switch object pin')
            bodies[key],generated = switch_check.audit_object(src,data,key,obj.functions,symbols)
            require(not (switches.keys() & generated.keys()),'duplicated switch function')
            switches.update(generated)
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
    require(switches.keys() <= exact.keys(),'unverified switch function')
    switch_check.validate(src,p,summary,switches,symbols)
    if switches:
        pins['tables']=sha((p/'tables.json').read_bytes())
    size = sum(len(fn.data) for _,fn in exact.values())
    totals = coverage(src,rows)
    table = totals["all"]
    require(len(exact) == table["exact_entries"] and size == table["matched_bytes"]
            and raw == table["raw_object_bytes"] and size-raw == table["requires_binding_bytes"]
            and symbolic >= table["m2_bytes"] and size >= table["m1_bytes"] >= table["m2_bytes"]
            and table["physical_bytes"] == 3602092 and table["unmatched_bytes"] == 3602092-size,
            "coverage bounds")
    require(totals == summary["coverage"] and summary["denominator_version"] == 1
            and src.unassigned == summary["unassigned_bytes"], "coverage")
    return dict(build=p.name,pins=pins,objects=len(objects),attempts=len(rows),exact=len(exact),
                bytes=size,raw=raw,bound=size-raw,exact_fixups=dict(relocations),linked=linked,
                coverage=totals,physical_symbolic=symbolic,index_sha256=INDEX_SHA,v1_sha256=HELPER_SHA,
                columns=["name","stock","compiled","exact","object_identical"],rows=verified)


def trials(src):
    controls = old.trials(src)
    failures = controls["negative_controls"]
    p = HERE.parent/"collision/trial22"
    spec = (p/"collision_diff.py").read_bytes()
    require(sha(spec) == "393f456c04b4769b15cc29ca0a16b47fdb506c137b3055ea9a90b82a9f1c8657"
            and sha((p/"build.json").read_bytes()) ==
            "0dce2936e5c06d370820dd5535cd3e5423ad2b950715a9c51867f84d79f5d073",
            "collision trial22")
    config = {n.targets[0].id:ast.literal_eval(n.value)
              for n in ast.parse(spec).body if isinstance(n,ast.Assign)}
    symbols = {k:v[0] for k,v in config["LABELS"].items()}
    symbols.update({v:k for k,v in config["SERVICES"].items()})
    symbols.update({k:v+src.gp for k,v in config["GP"].items()})
    symbols.update({n:v for _,_,_,v,n in config["GLOBALS"]["openArchive"]})
    obj = Labels(p/"fcm2.o")
    require(obj.sha == load(p/"build.json")["fcm2"]["sha256"], "trial22 object")
    fn = obj.functions["openArchive"]
    result = src.evaluate(ARCHIVE,fn,symbols)
    require(result["exact"] and result["stock"] == 520 and
            result["targets"]["400"] == [7,"archiveStart",START+4] and
            result["targets"]["404"] == [7,"archiveStart",START], "archive trial")
    controls["archive_pair"] = dict(sha256=obj.sha,words=[result["targets"][i] for i in ("400","404")])
    def reject(title,x=fn,s=symbols):
        require(not src.evaluate(ARCHIVE,x,s)["exact"],"accepted "+title)
        failures.append(title)
    def mutate(offset,byte):
        return replace(fn,data=fn.data[:offset]+bytes([byte])+fn.data[offset+1:])
    reject("archive GP+8",mutate(0x190,8))
    reject("archive high addend omitted",mutate(0x190,0))
    reject("archive low addend",mutate(0x194,4))
    reject("archive GP base",s={**symbols,"archiveStart":START+4})
    reject("archive high alias",replace(fn,refs=tuple(
        (i,t,"alias" if i==0x190 else n) for i,t,n in fn.refs)),{**symbols,"alias":START})
    reject("archive low alias",replace(fn,refs=tuple(
        (i,t,"alias" if i==0x194 else n) for i,t,n in fn.refs)),{**symbols,"alias":START})
    reject("archive unrelated addend",mutate(228,4))
    sample = b"ABCD1234ABCD1234"
    a = key("game",sample,{0:4},0,8)
    require(a == key("game",sample,{8:4},8,16), "relative equivalent")
    for title,b in [("changed target segment",key("game",sample,{8:0x10004},8,16)),
                    ("changed relocation offset",key("game",sample,{12:4},8,16)),
                    ("changed relocation type",key("game",sample,{8:5},8,16)),
                    ("changed category",key("support",sample,{8:4},8,16)),
                    ("changed text",key("game",sample[:-1]+b"x",{8:4},8,16))]:
        require(a!=b,"merged "+title)
        failures.append(title)
    # An unreviewed alias cannot suppress a later independently reviewed representative.
    for pc,(cat,size,canonical,linear) in src.registry.items():
        if pc != canonical:
            def make(addr,flag):
                return dict(pc=f"{addr:08x}",category=cat,canonical=canonical,stock=size,
                            exact=True,symbolic=flag,object_identical=True)
            rows = [make(canonical,False),make(pc,True)]
            report = coverage(src,rows)["all"]
            require(report["m1_bytes"] == report["m2_bytes"] == size
                    and report["matched_bytes"] == 2*size, "merging aliases")
            rows[1]["symbolic"] = False
            require(coverage(src,rows)["all"]["m2_bytes"] == 0, "unreviewed alias")
            controls["alias_pair"] = [canonical,pc,size]
            failures.extend(["double-counted alias","unreviewed symbolic alias"])
            break
    require("alias_pair" in controls, "missing duplicate control")
    return controls


def main():
    args = sys.argv[1:]
    write = "--write" in args
    requested = [int(a) for a in args if a != "--write"] or sorted(
        int(p.stem.split("-")[-1]) for p in HERE.glob("v2-build-*.json"))
    require(requested, "supply one or more build numbers")
    src = Source()
    try:
        controls = trials(src)
        save(HERE/"v2-trials.json",controls,write)
        print(len(controls["negative_controls"]), "rejected corruptions")
        for num in requested:
            p = HERE.parent/f"build-{num:04d}"
            result = validate_rows(src,p,write)
            save(HERE/("v2-"+p.name+".json"),result,write)
            print(p.name, result["attempts"],"attempts",result["exact"],"exact",
                  result["raw"],"raw bytes",result["bound"],"bound bytes",result["coverage"]["all"]["m1_bytes"], "M1",result["coverage"]["all"]["m2_bytes"], "M2",result["linked"])
    finally:
        src.images.clear()


if __name__ == "__main__":
    main()


