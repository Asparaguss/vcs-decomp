"""Path-independent object comparison for independent checkouts only."""
import hashlib
import json

DEBUG = {'.debug', '.debug_sfnames', '.debug_srcinfo', '.debug_str', '.rel.debug'}


def fingerprint(module, raw):
    def sha(blob):
        return hashlib.sha256(blob).hexdigest()

    elf = module.Elf(raw)
    sections = []
    for s in elf.sections:
        row = [s.index, s.name, s.kind, s.addr, s.flags, s.info, s.link, s.align, s.entry]
        if s.name in DEBUG:
            assert not s.flags & 2
        else:
            row.extend((s.size, sha(elf.section(s))))
        sections.append(row)
    funcs = {name: [fn.section, fn.offset, sha(fn.body), fn.relocs]
             for name, fn in elf.functions().items()}
    return sha(json.dumps([sections, funcs], sort_keys=True, separators=(',', ':')).encode())