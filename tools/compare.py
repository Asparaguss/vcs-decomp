"""Compare the function bodies and ordered relocations of local SNC objects."""
import argparse
from collections import defaultdict
import json
import os
from pathlib import Path
import struct
import subprocess
import tempfile

from check import ROOT, read, require, sha, snapshot


def functions(data):
    """Read little-endian ELF32/MIPS objects produced by the checkpoint compiler."""
    require(data[:6] == b"\x7fELF\x01\x01" and struct.unpack_from("<HH", data, 16) == (1, 8),
            "Expected an ELF32 little-endian MIPS relocatable object")
    offset, = struct.unpack_from("<I", data, 32)
    stride, count = struct.unpack_from("<HH", data, 46)
    require(stride == 40 and offset + stride * count <= len(data), "Invalid sections")
    sections = [struct.unpack_from("<10I", data, offset + stride * i) for i in range(count)]

    def section(index):
        start, length = sections[index][4:6]
        require(start + length <= len(data), f"Invalid section {index}")
        return data[start:start + length]

    symtab, = (i for i, header in enumerate(sections) if header[1] == 2)
    strings = section(sections[symtab][6])
    symbols = []
    for pos, start, size, info, _, idx in struct.iter_unpack("<IIIBBH", section(symtab)):
        name = strings[pos:strings.index(b"\0", pos)].decode("ascii")
        symbols.append((name, start, size, info, idx))
    relocs = defaultdict(list)
    for i, header in enumerate(sections):
        if header[1] != 9:  # SHT_REL
            continue
        require(header[6] == symtab and header[9] == 8, "Unexpected relocation format")
        for site, info in struct.iter_unpack("<II", section(i)):
            relocs[header[7]].append((site, info & 255, symbols[info >> 8][0]))

    result = {}
    for name, start, size, info, idx in symbols:
        if info not in (2, 18) or not size or idx >= count or not sections[idx][2] & 4:
            continue
        end = start + size
        require(name not in result and end <= sections[idx][5], f"Invalid symbol {name}")
        # Keep the original relocation order, including HI16/LO16 pairs.
        refs = [(site - start, kind, symbol) for site, kind, symbol in relocs[idx]
                if start <= site < end]
        body = section(idx)[start:end]
        result[name] = sha(body), sha(json.dumps(refs, separators=(",", ":")).encode())
    return result


def compile_one(compiler, path, flags):
    with tempfile.TemporaryDirectory(prefix="vcs-") as tmp:
        obj = Path(tmp) / "unit.o"
        subprocess.run([compiler, *flags, "-c", ROOT / path, "-o", obj], check=True,
                       cwd=ROOT, env=dict(os.environ, TMP=tmp, TEMP=tmp), timeout=90)
        return obj.read_bytes()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    source = parser.add_mutually_exclusive_group(required=True)
    source.add_argument("--compiler", type=Path, help="Local pspsnc.exe (Windows)")
    source.add_argument("--objects", type=Path, help="Existing objects, e.g. DIR/radaricons/radar_icons.o")
    parser.add_argument("--unit", help="Limit to one source path, e.g. src/radaricons/radar_icons.cpp")
    args = parser.parse_args()
    rows, checksums = snapshot()
    profiles = read("config/profiles.json")
    groups = defaultdict(list)
    for row in rows:
        if not args.unit or args.unit == row["source"]:
            groups[row["source"]].append(row)
    if not groups:
        parser.error("Use a source path from progress.csv")
    if args.compiler:
        compiler = args.compiler.resolve(strict=True)
        require(sha(compiler.read_bytes()) ==
                "b02e70f0319f1309171deeac730e6b821a0a91afb536e65ee61e2a85962621c2",
                "Expected the checkpoint PSPSNC 1.2.7503.0 driver")
    checked = 0
    for path, group in sorted(groups.items()):
        if args.compiler:
            data = compile_one(compiler, path, profiles[group[0]["profile"]])
        else:
            obj = args.objects / Path(path).relative_to("src").with_suffix(".o")
            data = obj.read_bytes()
        functions_in_unit = functions(data)
        for row in group:
            name = row["name"]
            _, body, relocs = checksums[row["address"]]
            require(name in functions_in_unit, f"{path}: missing {name}")
            actual_body, actual_relocs = functions_in_unit[name]
            require(body == actual_body, f"{path}: {name} instruction bytes differ")
            require(relocs == actual_relocs, f"{path}: {name} relocations differ")
            checked += 1
    print(f"{checked:,} function bodies and relocation lists agree in {len(groups)} unit(s).")
    print("Comparison against checkpoint objects only. Match credit is unchanged.")


if __name__ == "__main__":
    main()
