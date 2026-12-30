"""Compare one standalone C++ candidate against an arbitrary span of the reference module.

Companion to tools/check.py and tools/compare.py for investigating functions that are
not yet in progress.csv. Requires your own copy of ULUS10160 v1.03's unrelocated module
and an unmodified SN Systems PSP SNC 1.2.7503.0 driver, both supplied as arguments.

Two details this handles that a naive body/relocation comparison gets wrong:
  1. .rel.text sites are module-relative (0..0x36ef1c), not full 0x08804000-based VAs.
  2. R_MIPS_GPREL16 (kind 7) relocations are resolved by the static linker: the module
     holds the resolved 16-bit offset with no relocation, while the compiler object
     holds the opcode plus an unresolved relocation.
"""
import argparse
import hashlib
import json
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

BASE = 0x08804000
MODULE_SHA = "85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f"
DRIVER_SHA = "b02e70f0319f1309171deeac730e6b821a0a91afb536e65ee61e2a85962621c2"


def load_module(path):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != MODULE_SHA:
        raise ValueError("Expected the unrelocated ULUS10160 v1.03 module")
    shoff, = struct.unpack_from("<I", data, 32)
    stride, count = struct.unpack_from("<HH", data, 46)
    secs = [struct.unpack_from("<10I", data, shoff + stride * i) for i in range(count)]
    shstr, = struct.unpack_from("<H", data, 46 + 4)
    st = secs[shstr]
    strtab = data[st[4]:st[4] + st[5]]
    byname = {strtab[s[0]:strtab.index(b"\0", s[0])].decode(): s for s in secs}
    phoff, = struct.unpack_from("<I", data, 28)
    phentsize, phnum = struct.unpack_from("<HH", data, 42)
    segs = [struct.unpack_from("<8I", data, phoff + phentsize * i) for i in range(phnum)]
    return data, byname, segs


def va_to_off(va, data):
    shoff, = struct.unpack_from("<I", data, 32)
    stride, count = struct.unpack_from("<HH", data, 46)
    for i in range(count):
        s = struct.unpack_from("<10I", data, shoff + stride * i)
        if s[1] == 1 and s[5] and s[3] <= va < s[3] + s[5]:
            return s[4] + (va - s[3])
    raise ValueError("unmapped module VA %08x" % va)


def original_relocs(data, byname, segs, start, end):
    """(site, type) pairs in module-relative coordinates [start, end)."""
    s = byname[".rel.text"]
    blob = data[s[4]:s[4] + s[5]]
    out = []
    for pos, tag in struct.iter_unpack("<II", blob):
        seg = (tag >> 8) & 255
        if seg >= len(segs):
            continue
        site = segs[seg][2] + pos
        if start <= site < end:
            out.append((site - start, tag & 255))
    return out


def original_span(data, byname, segs, addr, size):
    rel = va_to_off(addr - BASE, data)
    return data[rel:rel + size], original_relocs(data, byname, segs, addr - BASE, addr - BASE + size)


def object_functions(objdata):
    """{name: (body_bytes, [(site, kind, symbol), ...])} from an ELF32/MIPS SNC object."""
    off, = struct.unpack_from("<I", objdata, 32)
    stride, count = struct.unpack_from("<HH", objdata, 46)
    secs = [struct.unpack_from("<10I", objdata, off + stride * i) for i in range(count)]

    def section(i):
        return objdata[secs[i][4]:secs[i][4] + secs[i][5]]

    symtab, = (i for i, h in enumerate(secs) if h[1] == 2)
    strings = section(secs[symtab][6])
    syms = []
    for pos, start, size, info, _, idx in struct.iter_unpack("<IIIBBH", section(symtab)):
        name = strings[pos:strings.index(b"\0", pos)].decode("ascii")
        syms.append((name, start, size, info, idx))
    relmap = {}
    for i, h in enumerate(secs):
        if h[1] != 9:
            continue
        for site, info in struct.iter_unpack("<II", section(i)):
            relmap.setdefault(h[7], []).append((site, info & 255, syms[info >> 8][0]))
    res = {}
    for name, start, size, info, idx in syms:
        if info not in (2, 18) or not size or idx >= count or not secs[idx][2] & 4:
            continue
        body = section(idx)[start:start + size]
        refs = [(site - start, kind, sym) for site, kind, sym in relmap.get(idx, [])
                if start <= site < start + size]
        res[name] = (body, refs)
    return res


def compare(body, refs, orig, orefs, expected_size):
    """Return (ok, first_difference)."""
    refsites = [(s, k) for s, k, _ in refs]
    gp_sites = {s for s, k in refsites if k == 7}
    nongp = [(s, k) for s, k in refsites if k != 7]
    reloc_sites = {s for s, _ in orefs} | {s for s, _ in nongp}
    first = None
    for i in range(0, min(len(body), len(orig)), 4):
        wa, = struct.unpack_from("<I", body, i)
        wb, = struct.unpack_from("<I", orig, i)
        if i in gp_sites:
            # GP-relative offset resolved by the static linker: compare opcode/register bits.
            if (wa & 0xffff0000) != (wb & 0xffff0000):
                first = (i, wa, wb)
                break
            continue
        if i in reloc_sites:
            continue
        if wa != wb:
            first = (i, wa, wb)
            break
    body_ok = (first is None and len(body) == expected_size)
    reloc_ok = (nongp == orefs)
    detail = ""
    if first:
        detail = "first differing word at +%d: got %08x want %08x" % first
    elif len(body) != expected_size:
        detail = "size %d != expected %d" % (len(body), expected_size)
    elif not reloc_ok:
        detail = "relocations differ: compiled %s vs original %s" % (nongp[:8], orefs[:8])
    return body_ok and reloc_ok, detail


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--reference", type=Path, required=True, help="Unrelocated ULUS10160 v1.03 module")
    ap.add_argument("--compiler", type=Path, required=True, help="Unmodified pspsnc.exe (or wrapper)")
    ap.add_argument("--driver", type=Path, help="pspsnc.exe to hash-check when --compiler is a wrapper")
    ap.add_argument("--repo", type=Path, default=Path(__file__).resolve().parents[1])
    ap.add_argument("--addr", type=lambda x: int(x, 16), required=True)
    ap.add_argument("--size", type=int)
    ap.add_argument("--profile", default="gp")
    ap.add_argument("--cpp", type=Path)
    args = ap.parse_args()

    data, byname, segs = load_module(args.reference)
    driver = args.driver or args.compiler
    if hashlib.sha256(driver.read_bytes()).hexdigest() != DRIVER_SHA:
        raise ValueError("Expected the checkpoint PSPSNC 1.2.7503.0 driver")
    profiles = json.loads((args.repo / "config/profiles.json").read_text())
    flags = profiles[args.profile]

    if args.cpp is None:
        size = args.size or 64
        body, orefs = original_span(data, byname, segs, args.addr, size)
        print("original", hex(args.addr), "size", size,
              "sha256", hashlib.sha256(body).hexdigest())
        print("words:", " ".join("%08x" % w for w in struct.unpack("<%dI" % (size // 4), body)))
        print("relocs:", orefs)
        return

    with tempfile.TemporaryDirectory(prefix="vcs-candidate-") as tmp:
        obj = Path(tmp) / "unit.o"
        subprocess.run([str(args.compiler), *flags, "-c", str(args.cpp), "-o", str(obj)],
                       check=True, cwd=args.repo)
        funcs = object_functions(obj.read_bytes())
    name = args.cpp.stem
    if name not in funcs:
        if len(funcs) == 1:
            name = next(iter(funcs))
        else:
            raise SystemExit("name the .cpp file after its extern \"C\" function")
    body, refs = funcs[name]
    expected = args.size or len(body)
    orig, orefs = original_span(data, byname, segs, args.addr, expected)
    ok, detail = compare(body, refs, orig, orefs, expected)
    print("EXACT" if ok else "DIFF", hex(args.addr), name, "size", len(body), detail)


if __name__ == "__main__":
    main()
