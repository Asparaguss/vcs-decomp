"""Read candidate submissions as data. This module never executes or compiles a PR."""
import csv
import hashlib
import io
import json
from pathlib import Path
import posixpath
import re


INDEX = Path("verification/kit/outputs/VCS-Research/clean-match-r1/reference")
BASE = 0x08804000
EXAMPLE = "examples/queue_pair/manifest.json"
ADDRESS = re.compile(r"0x[0-9a-fA-F]{8}")
SYMBOL = re.compile(r"[A-Za-z_][A-Za-z_0-9]*")
UNRESOLVED = re.compile(r"[A-Za-z_.$][A-Za-z_0-9.$]*")
PART = r"[A-Za-z0-9_][A-Za-z0-9_.-]*"
SOURCE = re.compile(rf"candidates/{PART}/(?:{PART}/)*{PART}\.cpp")
ASSEMBLY = ("none", "barrier", "instructions")
TEXT_FIELDS = {"boundary", "name", "behavior", "assumptions", "checks", "test"}
FIELDS = TEXT_FIELDS | {"address", "size", "source", "symbol", "profile", "bindings", "assembly"}


def _require(ok, message):
    if not ok:
        raise ValueError(message)


def _unique(pairs):
    result = {}
    for key, value in pairs:
        _require(key not in result, f"duplicate JSON key {key!r}")
        result[key] = value
    return result


def _file(path):
    _require(path.resolve() == path and path.is_file(), f"missing or redirected file {path}")
    return path


def _rows(path):
    with path.open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream))


def _pinned(trusted, name):
    rel = INDEX / name
    expected = json.loads((trusted / "verification/manifest.json").read_bytes())
    raw = _file(trusted / rel).read_bytes()
    key = rel.relative_to("verification").as_posix()
    _require(hashlib.sha256(raw).hexdigest() == expected.get(key), f"changed reference file {key}")
    return raw


def _extents(trusted, strict):
    result = {}
    for row in csv.DictReader(io.StringIO(_pinned(trusted, "functions.csv").decode("utf-8"))):
        if row["section"] != ".text" or row["contiguous_from_entry"] != "True":
            continue
        if strict and (row["canonical"] != row["pc"] or row["catalogued"] != "True"):
            continue
        pc, size = int(row["pc"], 16), int(row["bytes"])
        if row["ranges"] == f"{pc:08x}-{pc + size:08x}":
            result[pc] = size
    return result


def boundaries(trusted):
    """Only these independently indexed entries qualify for byte comparison."""
    return _extents(trusted, strict=True)


# This is a conservative source check, not a C++ parser. Inspect literal quoted
# includes recursively, even in conditionals. Comments and strings may mention asm.
TOKENS = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\\n])*"|'
                    r"'(?:\\.|[^'\\\n])*'")
INCLUDE = re.compile(r"(?m)^[ \t]*(?:#|%:)[ \t]*include\b([^\n]*)")
ASM = re.compile(r"\b(?:asm|__asm__|__asm)\b")
EMPTY = re.compile(r'\s*(?:(?:volatile|__volatile__|__volatile)\s*)?\(\s*(?:""\s*)+[:)]')

# Catch the common standalone C-linkage collisions without guessing at C++
# types, macros or overload resolution. Leave complex declarators to review.
DECL = re.compile(r'\s*([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*\(([^(){};]*)\)\s*([;{])')
SCALAR = re.compile(r'(bool|char|short|int|long|float|double)(?:\s+[A-Za-z_]\w*)?')


def _declarations(code):
    for tag in re.finditer(r'\bextern\s*"C"\s*', code):
        pos = tag.end()
        if code[pos:pos + 1] != "{":
            found = DECL.match(code, pos)
            if found:
                yield found.groups()
            continue
        # Inspect a block of simple prototypes. Stop at any nested definition.
        pos += 1
        while True:
            found = DECL.match(code, pos)
            if not found:
                break
            yield found.groups()
            if found[4] == "{":
                break
            pos = found.end()


def _check_declarations(cache):
    owners, signatures = {}, {}
    for path, (_, _, declarations) in cache.items():
        for result, name, args, end in declarations:
            if end == "{":
                if name in owners:
                    raise ValueError(f"duplicate C definition {name} in {owners[name].name} and {path.name}")
                owners[name] = path
            if result != "void" and not SCALAR.fullmatch(result):
                continue
            parts = [] if args.strip() in ("", "void") else args.split(",")
            parsed = [SCALAR.fullmatch(arg.strip()) for arg in parts]
            if all(parsed):
                signature = (result, tuple(item[1] for item in parsed))
                prior, origin = signatures.setdefault(name, (signature, path))
                _require(prior == signature, f"conflicting C declarations for {name} in {origin.name} and {path.name}")


def _inspect(path):
    text = _file(path).read_text(encoding="utf-8-sig").replace("\\\n", "")
    _require("\0" not in text, f"binary content in {path}")
    code = TOKENS.sub(lambda m: " " if m[0].startswith("/") else m[0], text)
    headers = []
    for match in INCLUDE.finditer(code):
        quoted = re.fullmatch(r'"([A-Za-z0-9_./-]+\.(?:h|hpp))"', match[1].strip())
        _require(quoted and not quoted[1].startswith("/"), f"expected local quoted header in {path}")
        headers.append(quoted[1])
    # Keep offsets intact so the empty asm template can be checked in the source.
    masked = TOKENS.sub(lambda m: " " * len(m[0]), code)
    rank = 0
    for match in ASM.finditer(masked):
        if not EMPTY.match(code, match.end()):
            return 2, headers, list(_declarations(code))
        rank = 1
    return rank, headers, list(_declarations(code))


def _assembly(root, trusted, folder, source, cache, included):
    pending, visited = [source], set()
    rank = 0
    while pending:
        name = pending.pop()
        if name in visited:
            continue
        visited.add(name)
        if name.startswith("src/"):
            base = trusted
        else:
            _require(name.startswith(folder + "/"), f"include outside submission or src/ in {source}")
            base = root
        path = base / name
        if path not in cache:
            cache[path] = _inspect(path)
        if included is not None:
            included.add(path)
        level, headers, _ = cache[path]
        rank = max(rank, level)
        for header in headers:
            pending.append(posixpath.normpath(posixpath.join(posixpath.dirname(name), header)))
    return ASSEMBLY[rank]


def _symbols(trusted):
    result = {}
    for path in (trusted / "src").glob("*/unit.json"):
        unit = json.loads(path.read_bytes())
        for field in ("functions", "imports"):
            for name, addr in unit[field].items():
                address = int(addr, 16)
                _require(result.setdefault(name, address) == address, f"conflicting checkpoint symbol {name}")
    return result


def _manifest(root, path, example):
    rel = path.relative_to(root).as_posix()
    if example:
        _require(rel == EXAMPLE, f"expected {EXAMPLE}")
    else:
        _require(re.fullmatch(rf"candidates/{PART}/manifest\.json", rel), f"invalid manifest path {rel}")
    data = json.loads(_file(path).read_text(encoding="utf-8"), object_pairs_hook=_unique)
    _require(isinstance(data, dict) and set(data) == {"version", "compiler", "environment", "functions"},
             f"{rel} requires version, compiler, environment and functions only")
    _require(type(data["version"]) is int and data["version"] == 1, f"unsupported manifest version in {rel}")
    _require(data["compiler"] == "1.2.7503.0", f"expected compiler 1.2.7503.0 in {rel}")
    _require(isinstance(data["environment"], str) and data["environment"].strip(), f"missing environment in {rel}")
    entries = data["functions"]
    _require(isinstance(entries, list) and entries, f"expected a nonempty functions array in {rel}")
    return entries


def _fields(row, profiles, location):
    _require(isinstance(row, dict), f"{location} must be an object")
    _require(set(row) == FIELDS, f"{location} missing or unexpected fields {sorted(FIELDS ^ row.keys())}")
    for key in FIELDS - {"size", "bindings"}:
        _require(isinstance(row[key], str) and row[key].strip(), f"{location} requires nonempty {key}")
    _require(ADDRESS.fullmatch(row["address"]), f"{location} requires an eight-digit hex address with 0x")
    _require(type(row["size"]) is int and row["size"] > 0 and row["size"] % 4 == 0,
             f"{location} requires a positive size in whole instructions")
    _require(row["profile"] in profiles, f"{location} unknown compiler profile")
    _require(SYMBOL.fullmatch(row["symbol"]), f"{location} invalid emitted symbol")
    _require(isinstance(row["bindings"], dict), f"{location} bindings must be a symbol-to-address object")
    for name, target in row["bindings"].items():
        allowed = UNRESOLVED if target is None else SYMBOL
        _require(allowed.fullmatch(name) and name != row["symbol"], f"{location} invalid binding {name!r}")
        _require(target is None or isinstance(target, str) and ADDRESS.fullmatch(target),
                 f"{location} {name} requires an eight-digit hex address with 0x or null")


def validate(root, manifests, *, example=False, trusted=None, included=None):
    """Return original entries. The caller must handle unknown bounds, null bindings and assembly.

    In CI, root is the untrusted submission and trusted is the separate base
    checkout. All paths are absolute. An optional set collects the files read
    for each source and its transitive header dependencies.
    """
    trusted = trusted or root
    _require(manifests and (not example or len(manifests) == 1), "expected candidate manifest paths")
    profiles = json.loads((trusted / "config/profiles.json").read_bytes())
    layout = json.loads(_pinned(trusted, "layout.json"))
    end = BASE + next(s["size"] for s in layout["sections"] if s["name"] == ".text")
    indexed = _extents(trusted, strict=False)
    symbols = _symbols(trusted)
    ranges = []
    for row in _rows(trusted / "progress.csv"):
        pc = int(row["address"], 16)
        if not example or pc != 0x08819dd4:
            ranges.append((pc, pc + int(row["bytes"]), row["source"]))
    result, cache, units, exports = [], {}, {}, set()
    for path in manifests:
        folder = path.parent.relative_to(root).as_posix()
        for index, row in enumerate(_manifest(root, path, example)):
            where = f"{folder}/manifest.json functions[{index}]"
            _fields(row, profiles, where)
            source, symbol, size = row["source"], row["symbol"], row["size"]
            pc = int(row["address"], 16)
            if example:
                _require((source, symbol, pc, size) == ("src/queue_pair/member.cpp", "startQueuePair", 0x08819dd4, 80)
                         and row["profile"] == "gp" and row["bindings"] == {"initQueue": "0x08b65ea0"},
                         "expected the published queue pair example")
            else:
                _require(SOURCE.fullmatch(source) and source.startswith(folder + "/"),
                         f"{where} source must be a repo-relative .cpp under {folder}")
            _require(pc % 4 == 0 and BASE <= pc < pc + size <= end, f"{where} range outside aligned .text")
            if pc in indexed:
                _require(size == indexed[pc], f"{where} indexed size for {pc:#010x} is {indexed[pc]}")
            ranges.append((pc, pc + size, source))
            _require(units.setdefault(source, row["profile"]) == row["profile"], f"multiple profiles for {source}")
            _require(symbol not in exports, f"{where} duplicate emitted symbol {symbol}")
            exports.add(symbol)
            for name, target in {symbol: row["address"], **row["bindings"]}.items():
                if target is None:
                    continue
                addr = int(target, 16)
                _require(any(BASE + seg[2] <= addr < BASE + seg[2] + seg[5] for seg in layout["segments"]),
                         f"{where} {name} outside mapped segments")
                prior = symbols.setdefault(name, addr)
                _require(prior == addr, f"{where} conflicting symbol {name} at {target}, previously {prior:#010x}")
            actual = _assembly(root, trusted, folder, source, cache, included)
            _require(actual == row["assembly"], f"{where} declare assembly as {actual!r} for {source}")
            result.append(row)
    _check_declarations(cache)
    ranges.sort()
    for left, right in zip(ranges, ranges[1:]):
        _require(left[1] <= right[0], f"overlap at {right[0]:#010x} between {left[2]} and {right[2]}")
    return result
