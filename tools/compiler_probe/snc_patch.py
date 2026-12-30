"""Append a static import of snc_hook.dll to a private copy of pspcor.exe.

Usage: python3 snc_patch.py --src <your-own-snc-dir> --dst <private-hooked-copy>
The source compiler directory is never modified.
"""
import argparse
import shutil
import struct
from pathlib import Path


def iat_for(blob, name):
    dos, = struct.unpack_from('<I', blob, 0x3c)
    coff = dos + 4
    nsect, = struct.unpack_from('<H', blob, coff + 2)
    opt_size, = struct.unpack_from('<H', blob, coff + 16)
    opt = coff + 20
    imp_rva, = struct.unpack_from('<I', blob, opt + 96 + 8)
    sections = [struct.unpack_from('<8sIIIIIIHHI', blob, opt + opt_size + 40 * i)
                for i in range(nsect)]

    def rva2off(rva):
        for s in sections:
            if s[2] <= rva < s[2] + max(s[1], s[3]):
                return s[4] + (rva - s[2])
        raise ValueError(hex(rva))

    pos = rva2off(imp_rva)
    while True:
        orig_thunk, _, _, _, ft = struct.unpack_from('<IIIII', blob, pos)
        if not (orig_thunk or ft):
            break
        tpos = rva2off(orig_thunk or ft)
        idx = 0
        while True:
            v, = struct.unpack_from('<I', blob, tpos)
            if not v:
                break
            sym = 'ordinal:%d' % (v & 0xffff) if v & 0x80000000 else blob[rva2off(v) + 2:].split(b'\0')[0].decode()
            if sym == name:
                return 0x400000 + ft + 4 * idx, sections, opt, coff, nsect, opt_size
            tpos += 4
            idx += 1
        pos += 20
    raise ValueError(name)


def patch_pspcor(path):
    blob = bytearray(path.read_bytes())
    iat, sections, opt, coff, nsect, opt_size = iat_for(blob, 'LoadLibraryA')
    image_size, = struct.unpack_from('<I', blob, opt + 56)
    file_align, = struct.unpack_from('<I', blob, opt + 36)
    sect_align, = struct.unpack_from('<I', blob, opt + 32)
    old_imp_rva, old_imp_size = struct.unpack_from('<II', blob, opt + 96 + 8)
    old_descs = bytes(blob[old_imp_rva:old_imp_rva + old_imp_size])
    assert len(old_descs) == 60, 'unexpected import descriptor count'

    last = sections[-1]
    sec_va = ((image_size + sect_align - 1) // sect_align) * sect_align
    sec_raw = ((last[4] + last[3] + file_align - 1) // file_align) * file_align
    dll = b'snc_hook.dll'
    descs, int_, iat_va, hint = sec_va, sec_va + 0x50, sec_va + 0x60, sec_va + 0x70
    data = bytearray(file_align)
    data[0x00:0x28] = old_descs[:40]  # keep original descriptors
    struct.pack_into('<IIIII', data, 0x28, int_, 0, 0, hint + 2, iat_va)
    # 0x3c..0x50 is the null terminator
    struct.pack_into('<II', data, 0x50, hint, 0)
    struct.pack_into('<II', data, 0x60, hint, 0)
    struct.pack_into('<H', data, 0x70, 0)
    data[0x72:0x72 + len(dll)] = dll

    hdr = struct.pack('<8sIIIIIIHHI', b'.snchook', len(data), sec_va, len(data), sec_raw,
                      0, 0, 0, 0, 0xC0000040)
    struct.pack_into('<H', blob, coff + 2, nsect + 1)
    struct.pack_into('<I', blob, opt + 56,
                     sec_va + ((len(data) + sect_align - 1) // sect_align) * sect_align)
    struct.pack_into('<II', blob, opt + 96 + 8, descs, 0x50)
    blob[opt + opt_size + 40 * nsect:opt + opt_size + 40 * (nsect + 1)] = hdr
    assert len(blob) <= sec_raw
    blob.extend(b'\0' * (sec_raw - len(blob)))
    blob.extend(data)
    path.write_bytes(blob)
    print('patched', path.name, '-> appended import', dll.decode())


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--src', type=Path, required=True, help='your own unmodified SNC directory')
    ap.add_argument('--dst', type=Path, required=True, help='private destination directory')
    args = ap.parse_args()
    if args.dst.exists():
        shutil.rmtree(args.dst)
    shutil.copytree(args.src, args.dst)
    patch_pspcor(args.dst / 'pspcor.exe')


if __name__ == '__main__':
    main()
