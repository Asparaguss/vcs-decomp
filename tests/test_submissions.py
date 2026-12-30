"""Static intake of a separate, untrusted checkout with no compiler or game inputs."""
import contextlib
import io
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import check_submissions


class Submissions(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        self.area = self.root / "candidates" / "sample"

    def write(self, entry, text):
        path = self.area / entry
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        return path

    def batch(self, name="sample", assembly="none"):
        self.area = self.root / "candidates" / name
        path = self.write("sample.cpp", f'#include "helper.hpp"\nextern "C" int {name}() {{ return VALUE; }}\n')
        self.write("helper.hpp", "#define VALUE 5\n")
        row = dict(address="0x08807bd4", size=16, boundary="Unassigned range, extent unverified.",
                   source=path.relative_to(self.root).as_posix(), name=name, symbol=name, profile="gp",
                   bindings={"unusedImport": None}, assembly=assembly, behavior="Return five.",
                   assumptions="Synthetic fixture only.", checks="None.", test="Check the result.")
        self.write("manifest.json", json.dumps(dict(
            version=1, compiler="1.2.7503.0", environment="Static intake test", functions=[row])))

    def output(self):
        with contextlib.redirect_stdout(io.StringIO()) as log:
            check_submissions.check(self.root)
        return log.getvalue()

    def test_unrelated_changes(self):
        self.assertIn("No candidate submissions", self.output())

    def test_base_validator_only(self):
        self.batch()
        # A PR cannot replace the validator or the pinned profile table.
        (self.root / "tools").mkdir()
        (self.root / "tools/candidate_manifest.py").write_text("raise RuntimeError('untrusted')")
        (self.root / "config").mkdir()
        (self.root / "config/profiles.json").write_text("{}")
        run = subprocess.run([sys.executable, "-I", "-B", ROOT / "tools/check_submissions.py",
                              "--root", self.root], cwd=self.root, capture_output=True, text=True)
        self.assertEqual(run.returncode, 0, run.stderr)
        self.assertIn("boundary review", run.stdout)
        self.assertIn("unresolved symbol", run.stdout)
        self.assertIn("Static intake passed", run.stdout)

    def test_overlapping_batches(self):
        self.batch()
        self.batch("other")
        with self.assertRaisesRegex(ValueError, "overlap"):
            self.output()

    def test_assembly_in_a_header_requires_disclosure(self):
        self.batch()
        self.write("helper.hpp", 'inline void fence() { asm(""); }\n#define VALUE 5\n')
        with self.assertRaisesRegex(ValueError, "assembly"):
            self.output()
        self.batch(assembly="barrier")
        self.write("helper.hpp", 'inline void fence() { asm(""); }\n#define VALUE 5\n')
        self.assertIn("requires separate assembly review (barrier)", self.output())

    def test_missing_manifest(self):
        self.write("extra.cpp", "int extra();")
        with self.assertRaisesRegex(ValueError, "Missing batch manifest"):
            self.output()

    def test_orphan_files(self):
        self.batch()
        for name in ("extra.cpp", "sub/unused.hpp"):
            with self.subTest(name=name):
                path = self.write(name, "int extra();")
                with self.assertRaisesRegex(ValueError, "Unlisted source or unused header"):
                    self.output()
                path.unlink()

    def test_unsupported_content(self):
        self.batch()
        for name, text in [("dump.o", "object file"), ("notes.md", "binary\0payload"),
                           ("unexpected.json", "{}"), ("sub/manifest.json", "{}")]:
            with self.subTest(name=name):
                path = self.write(name, text)
                with self.assertRaises(ValueError):
                    self.output()
                path.unlink()

    def test_directory_link(self):
        self.batch()
        try:
            (self.area / "linked").symlink_to(self.root, target_is_directory=True)
        except OSError:
            self.skipTest("Symlinks unavailable on this host")
        with self.assertRaisesRegex(ValueError, "Links"):
            self.output()
