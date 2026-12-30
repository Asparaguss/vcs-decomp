"""Check all candidate manifests together. Never build or import submitted code."""
import argparse
from pathlib import Path
import sys

TRUSTED = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TRUSTED / "tools"))
import candidate_manifest as cm


def inventory(root):
    """Inspect every file, including those omitted from the manifests."""
    directory = root / "candidates"
    if not directory.exists() and not directory.is_symlink():
        return [], set()
    manifests, sources = [], set()
    pending = [directory]
    while pending:
        path = pending.pop()
        rel = path.relative_to(root)
        if path.is_symlink() or path.resolve(strict=True) != path:
            raise ValueError(f"Links are not accepted in candidate folders: {rel}")
        if path.is_dir():
            pending.extend(sorted(path.iterdir(), reverse=True))
            continue
        if not path.is_file():
            raise ValueError(f"Expected a regular file: {rel}")
        if path.name == "manifest.json" and len(rel.parts) == 3:
            manifests.append(path)
        elif path.suffix in {".cpp", ".h", ".hpp"} and len(rel.parts) >= 3:
            sources.add(path)
        elif path.suffix != ".md":
            raise ValueError(f"Unexpected candidate file: {rel}")
        if "\0" in path.read_text(encoding="utf-8"):
            raise ValueError(f"Expected text in {rel}")
    return manifests, sources


def check(root):
    root = root.resolve(strict=True)
    if not root.is_dir():
        raise ValueError("Expected the checkout containing candidates/")
    manifests, sources = inventory(root)
    if not manifests and not sources:
        print("No candidate submissions to check.")
        return
    missing = {root.joinpath(*p.relative_to(root).parts[:2], "manifest.json")
               for p in sources} - set(manifests)
    if missing:
        raise ValueError(f"Missing batch manifest: {min(missing).relative_to(root)}")

    # Validate in one call so conflicts between separate batches are visible.
    included = set()
    rows = cm.validate(root, manifests, trusted=TRUSTED, included=included)
    orphaned = sources - included
    if orphaned:
        raise ValueError(f"Unlisted source or unused header: {min(orphaned).relative_to(root)}")
    bounds = cm.boundaries(TRUSTED)
    for row in rows:
        address = row["address"]
        if bounds.get(int(address, 16)) != row["size"]:
            print(f"{address} needs independent boundary review.")
        if None in row["bindings"].values():
            print(f"{address} has unresolved symbol bindings.")
        if row["assembly"] != "none":
            print(f"{address} requires separate assembly review ({row['assembly']}).")
    print(f"Static intake passed for {len(rows)} functions in {len(manifests)} batches. "
          "No compilation, executable comparison or match credit.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=TRUSTED,
                        help="Checkout to inspect. The checker uses its own reference tables.")
    try:
        check(parser.parse_args().root)
    except (OSError, ValueError, RecursionError) as exc:
        # Keep PR-supplied names and messages on one plain log line.
        message = ascii(str(exc)).replace("##[", "# #[")
        print(f"Candidate intake failed: {message}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
