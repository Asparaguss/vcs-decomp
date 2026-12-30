"""Check the published snapshot. This does not assign new match credit."""
import argparse
import csv
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08804000
TEXT_OFFSET = 128
TEXT_SIZE = 3_600_156
EXECUTABLE = 3_602_092
MODULE = "85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def read(path):
    return json.loads((ROOT / path).read_text(encoding="utf-8"))


def require(cond, detail):
    if not cond:
        raise ValueError(detail)


def snapshot():
    pins = read("config/sources.json")
    files = {f.relative_to(ROOT).as_posix() for f in (ROOT / "src").rglob("*")
             if f.is_file() and f.suffix in {".cpp", ".hpp", ".json"}}
    require(files == pins.keys(), f"Source list changed: {files ^ pins.keys()}")
    for path in sorted(files):
        require(sha((ROOT / path).read_bytes()) == pins[path], f"Changed file: {path}")

    units = {p.parent: read(p) for p in (ROOT / "src").glob("*/unit.json")}
    profiles = read("config/profiles.json")
    checksums = read("config/checksums.json")
    with (ROOT / "progress.csv").open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))

    addresses = set()
    seen = set()
    end = BASE
    for row in rows:
        pc, size = int(row["address"], 16), int(row["bytes"])
        require(end <= pc and size > 0 and pc % 4 == size % 4 == 0
                and pc + size <= BASE + TEXT_SIZE, f"Bad range: {row}")
        end = pc + size
        addresses.add(row["address"])
        src = ROOT / row["source"]
        require(row["source"] in pins and src.suffix == ".cpp", row)
        unit = units[src.parent]
        require(row["profile"] in profiles
                and unit["profiles"][src.name] == row["profile"], row)
        require(int(unit["functions"][row["name"]], 16) == pc, row)
        require(row["status"] in {"raw", "bound", "unmatched"}, row)
        require(row["symbolic"] in {"0", "1"}, row)
        if row["status"] == "raw":
            original, body, _ = checksums[row["address"]]
            require(original == body, row)
        seen.add((src.parent, row["name"]))
    require(seen == {(folder, name) for folder, unit in units.items()
                     for name in unit["functions"]}, "Missing function in progress.csv")
    require(addresses == checksums.keys(), "Checksum index and CSV differ")
    return rows, checksums


def report(rows):
    exact = [r for r in rows if r["status"] != "unmatched"]
    matched = sum(int(r["bytes"]) for r in exact)
    raw = sum(int(r["bytes"]) for r in exact if r["status"] == "raw")
    m1 = {r["canonical"]: int(r["bytes"]) for r in exact}
    m2 = {r["canonical"]: int(r["bytes"]) for r in exact if r["symbolic"] == "1"}
    totals = len(rows), len(exact), matched, raw, sum(m1.values()), sum(m2.values())
    require(totals == (3255, 3251, 481396, 47764, 473052, 202132),
            f"Checkpoint 0234 totals differ: {totals}")
    print(f"0234   {matched:,} / {EXECUTABLE:,} executable bytes ({matched / EXECUTABLE:.4%})")
    print(f"       {len(exact):,} exact entries, {len(rows) - len(exact)} unmatched")
    print(f"       {raw:,} raw + {matched - raw:,} bound bytes")
    print(f"       {sum(m1.values()):,} M1 bytes, {sum(m2.values()):,} M2 bytes")


def reference(path, rows, checksums):
    module = path.read_bytes()
    require(sha(module) == MODULE, "Expected the US 1.03 module (see docs/verification.md)")
    for r in rows:
        start = TEXT_OFFSET + int(r["address"], 16) - BASE
        span = module[start:start + int(r["bytes"])]
        require(sha(span) == checksums[r["address"]][0], f"Stock span differs: {r['name']}")
    print(f"Reference module and {len(rows):,} recorded target spans agree.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, help="Local US 1.03 module, read only")
    args = parser.parse_args()
    rows, checksums = snapshot()
    report(rows)
    if args.reference:
        reference(args.reference, rows, checksums)


if __name__ == "__main__":
    main()
