"""Read ISO9660 directory records and public file metadata. No library or device access."""
import hashlib
import json
import struct
from pathlib import Path


HERE = Path(__file__).resolve().parent
RESEARCH = HERE.parents[1]
DIAG = RESEARCH.parent / "VCS-PSP2000-boot-diagnostics"
ORIGINAL_SHA = "f23bd934a9014493524a3d25d1b3a20aa6ee84ef419fdbd8f73d14dc46b38234"
STOCK_SHA = "85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f"
BIN = "/PSP_GAME/SYSDIR/EBOOT.BIN"
BOOT = "/PSP_GAME/SYSDIR/BOOT.BIN"
SFO = "/PSP_GAME/PARAM.SFO"
UMD = "/UMD_DATA.BIN"
class Invalid(ValueError):
    pass


def require(condition, reason):
    if not condition:
        raise Invalid(reason)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def dual(b, offset, n=4):
    a = int.from_bytes(b[offset:offset+n], "little")
    require(a == int.from_bytes(b[offset+n:offset+2*n], "big"), "ISO endian disagreement")
    return a


def records(f, length):
    def read(offset, size):
        require(0 <= offset < length and 0 <= size <= length-offset, "ISO extent")
        f.seek(offset)
        buf = f.read(size)
        require(len(buf) == size, "short ISO read")
        return buf

    pvd = read(16*2048,2048)
    require(pvd[:7] == b"\x01CD001\x01" and read(17*2048,7) == b"\xffCD001\x01", "volume descriptor")
    block = dual(pvd,128,2)
    require(block == 2048 and dual(pvd,80)*block == length, "volume length")
    directories, files = set(), {}
    pending = [("", pvd[156:190])]
    while pending:
        path, rec = pending.pop()
        offset, size = dual(rec,2)*block, dual(rec,10)
        require(not (rec[1] or rec[25]&0x80 or rec[26] or rec[27])
                and offset+size <= length, "unsupported directory flags or extent")
        if not rec[25] & 2:
            require(path not in files, "duplicate disc path")
            files[path] = (offset,size)
            continue
        require(offset not in directories and size <= 1<<20, "directory recursion")
        directories.add(offset)
        buf = read(offset,size)
        idx = 0
        while idx < size:
            n = buf[idx]
            if not n:
                idx = (idx//block+1)*block
                continue
            child = buf[idx:idx+n]
            require(len(child) == n >= 34 and 33+child[32] <= n, "directory record length")
            token = child[33:33+child[32]]
            if token not in (b"\x00",b"\x01"):
                pending.append((path+"/"+token.decode("ascii").split(";")[0], child))
            idx += n
    end = 0
    for offset, size in sorted(files.values()):
        require(offset >= end, "overlapping disc files")
        end = offset+size
    blobs = {k: read(*files[k]) for k in (UMD,SFO,BIN,BOOT)}
    info = {k: dict(offset=files[k][0], bytes=len(v), sha256=sha(v)) for k,v in blobs.items()}
    outside = length-sum(size for _,size in files.values())
    return dict(bytes=length, named_files=len(files), directories=len(directories), selected=info,
                outside_named_file_payloads=outside, overlaps=0), blobs


def sfo(raw):
    require(raw[:4] == b"\x00PSF", "SFO magic")
    keys, values, n = struct.unpack_from("<3I",raw,8)
    require(20+16*n <= keys <= values <= len(raw), "SFO layout")
    fields = {}
    for key, fmt, size, maximum, pos in struct.iter_unpack("<HHIII",raw[20:20+n*16]):
        require(size <= maximum and pos+maximum <= len(raw)-values and keys+key < values, "SFO range")
        label = raw[keys+key:values].split(b"\x00")[0].decode()
        value = raw[values+pos:values+pos+size]
        fields[label] = value.rstrip(b"\x00").decode() if fmt == 0x204 else int.from_bytes(value,"little")
    return fields


def image(path, length, expected):
    stat = path.stat()
    require(stat.st_size == length, "wrong disc size")
    with path.open("rb") as f:
        result, blobs = records(f,length)
        hasher = hashlib.sha256()
        f.seek(0)
        while data := f.read(4<<20):
            hasher.update(data)
    result["sha256"] = hasher.hexdigest()
    require(result["sha256"] == expected and stat.st_mtime_ns == path.stat().st_mtime_ns, "disc identity")
    return result, blobs


