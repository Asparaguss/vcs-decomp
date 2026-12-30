import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import candidate_manifest as cm


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(data if isinstance(data, str) else json.dumps(data), encoding="utf-8")
    return path


class CandidateManifest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        checkout = Path(tmp.name).resolve()
        self.base, self.pr = checkout / "base", checkout / "pr"
        write(self.base / "config/profiles.json", {"gp": ["-G8"], "debug": ["-g"]})
        write(self.base / "src/example/unit.json", {
            "functions": {"published": "08804000"}, "imports": {"globalFlag": "08b81003"}
        })
        write(self.base / "progress.csv", "address,bytes,source\n0x08804000,128,src/example/sample.cpp\n")
        write(self.base / cm.INDEX / "layout.json", {
            "sections": [{"name": ".text", "size": 0x300}],
            "segments": [[1, 0, 0, 0, 0, 0x400000]]
        })
        write(self.base / cm.INDEX / "functions.csv",
              "pc,section,bytes,contiguous_from_entry,canonical,catalogued,ranges\n"
              "08804080,.text,56,True,08804080,True,08804080-088040b8\n"
              "088040b8,.text,56,True,08804080,True,088040b8-088040f0\n"
              "088040f0,.text,16,False,088040f0,True,088040f0-08804100\n"
              "08804100,.text,16,True,08804100,False,08804100-08804110\n"
              "08804110,.stub,16,True,08804110,True,08804110-08804120\n")
        write(self.base / "verification/manifest.json", {
            path.relative_to(self.base / "verification").as_posix(): hashlib.sha256(path.read_bytes()).hexdigest()
            for path in (self.base / cm.INDEX).iterdir()
        })
        self.manifest = self.pr / "candidates/ui/manifest.json"
        self.entry = dict(address="0x08804080", size=56, boundary="index",
                          source="candidates/ui/entry.cpp", name="example", symbol="example",
                          profile="gp", bindings={"published": "0x08804000", "globalFlag": "0x08b81003"},
                          assembly="none", behavior="read flag", assumptions="byte access",
                          checks="uncompiled", test="clear flag")
        self.batch = dict(version=1, compiler="1.2.7503.0", environment="untested", functions=[self.entry])
        self.source = write(self.pr / self.entry["source"], "// No compilation during intake.\n")

    def validate(self, **kwargs):
        return cm.validate(self.pr, [write(self.manifest, self.batch)], trusted=self.base, **kwargs)

    def test_reference_example_and_schema(self):
        rows = cm.validate(ROOT, [ROOT / cm.EXAMPLE], example=True)
        self.assertEqual(len(rows), 1)
        self.assertEqual(cm.boundaries(ROOT)[int(rows[0]["address"], 16)], rows[0]["size"])
        schema = json.loads((ROOT / "docs/candidate.schema.json").read_bytes())
        fields = schema["$defs"]["function"]
        self.assertEqual(set(fields["required"]), cm.FIELDS)
        self.assertEqual(set(fields["properties"]), cm.FIELDS)
        self.assertEqual(fields["properties"]["assembly"]["enum"], list(cm.ASSEMBLY))
        with self.assertRaises(ValueError):
            cm.validate(ROOT, [ROOT / cm.EXAMPLE])

    def test_modified_index_cannot_establish_size(self):
        index = self.base / cm.INDEX / "functions.csv"
        write(index, index.read_text().replace(",56,", ",52,"))
        with self.assertRaisesRegex(ValueError, "changed reference"):
            cm.boundaries(self.base)

    def test_unverified_boundaries_and_targets(self):
        self.assertEqual(cm.boundaries(self.base), {0x08804080: 56})
        self.entry.update(address="0x088040b8", bindings={"unresolved": None, "$LSW_1": None})
        self.assertEqual(self.validate(), [self.entry])
        self.entry.update(address="0x08804140", boundary="Unindexed, extent uncertain")
        self.assertEqual(self.validate(), [self.entry])

    def test_format_and_location(self):
        for field in cm.FIELDS:
            with self.subTest(field=field), self.assertRaises(ValueError):
                self.batch["functions"] = [{k: v for k, v in self.entry.items() if k != field}]
                self.validate()
        for change in ({"address": "08804080"}, {"address": "0x08804081"}, {"address": "0x088042fc"},
                       {"size": 52}, {"size": 0}, {"size": True}, {"name": " "}, {"profile": "-O3"},
                       {"flags": ["-O3"]}, {"source": "src/queue_pair/member.cpp"},
                       {"source": "candidates/ui/../ui/entry.cpp"}, {"source": "candidates/ui2/x.cpp"},
                       {"source": "C:/sample.cpp"}, {"symbol": "a b"}, {"symbol": "published"},
                       {"bindings": {"globalFlag": "0x08b81004"}}, {"bindings": {"x": "0xffffffff"}},
                       {"bindings": {"example": None}}, {"bindings": {"$LSW_1": "0x08804000"}}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                self.batch["functions"] = [dict(self.entry, **change)]
                self.validate()

    def test_top_level_and_duplicate_json_keys(self):
        for change in ({"compiler": "patched"}, {"version": True}, {"version": 2},
                       {"functions": []}, {"extraFlags": []}, {"environment": ""}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                cm.validate(self.pr, [write(self.manifest, dict(self.batch, **change))], trusted=self.base)
        raw = json.dumps(self.batch).replace('"published":', '"published": null, "published":')
        with self.assertRaisesRegex(ValueError, "duplicate JSON key"):
            cm.validate(self.pr, [write(self.manifest, raw)], trusted=self.base)

    def test_published_overlap_cannot_be_hidden_by_submission(self):
        self.entry.update(address="0x0880407c")
        write(self.pr / "progress.csv", "")
        with self.assertRaisesRegex(ValueError, "overlap"):
            self.validate()

    def test_cross_batch_conflicts_and_references(self):
        other = self.pr / "candidates/other/manifest.json"
        base = dict(self.entry, address="0x08804140", source="candidates/other/entry.cpp", symbol="second",
                    bindings={"example": "0x08804080", "common": "0x08b81003"})
        self.entry["bindings"]["common"] = "0x08b81003"
        write(self.pr / base["source"], "")

        def combined(**changes):
            batch = dict(self.batch, functions=[dict(base, **changes)])
            return cm.validate(self.pr, [write(other, batch), write(self.manifest, self.batch)], trusted=self.base)
        self.assertEqual(len(combined()), 2)
        for change in ({"symbol": "example", "bindings": {}}, {"address": "0x088040a0"},
                       {"bindings": {"common": "0x08b81004"}}, {"bindings": {"example": "0x08804140"}}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                combined(**change)

    def test_detect_conflicting_c_interfaces_across_sources(self):
        source = self.pr / "candidates/ui/second.cpp"
        self.batch["functions"].append(dict(self.entry, symbol="second", address="0x08804140",
                                             source=source.relative_to(self.pr).as_posix()))
        write(self.source, 'extern "C" { float sample(int n); }\nextern "C" int example() { return 1; }')
        write(source, 'extern "C" float sample(int index);')
        self.assertEqual(len(self.validate()), 2)
        for code in ('extern "C" float sample();', 'extern "C" float sample(float x);',
                     'extern "C" int sample(int);'):
            write(source, code)
            with self.assertRaisesRegex(ValueError, "conflicting C declarations"):
                self.validate()
        write(source, 'extern "C" int example() { return 2; }')
        with self.assertRaisesRegex(ValueError, "duplicate C definition"):
            self.validate()

    def test_shared_source_requires_one_profile(self):
        self.batch["functions"].append(dict(self.entry, symbol="second", address="0x08804140", profile="debug"))
        with self.assertRaisesRegex(ValueError, "multiple profiles"):
            self.validate()

    def test_assembly_classification_and_headers(self):
        write(self.source, '// asm("nop")\nconst char* s = "asm";\n#include "local.h"\n')
        local = write(self.source.parent / "local.h", '#include "../../src/example/import.hpp"\n#include "local.h"')
        trusted = write(self.base / "src/example/import.hpp", '/* asm("nop") */\n')
        included = set()
        self.validate(included=included)
        self.assertEqual(included, {self.source, local, trusted})
        for code, declared in [('asm volatile("" ::: "memory");', "barrier"),
                               ('__asm__ __volatile__ ( /*comment*/ "" : : "r"(i));', "barrier"),
                               ('as\\\nm ("nop");', "instructions"),
                               ('asm("" "nop");', "instructions")]:
            with self.subTest(code=code):
                write(local, code)
                self.entry["assembly"] = "none"
                with self.assertRaisesRegex(ValueError, declared):
                    self.validate()
                self.entry["assembly"] = declared
                self.validate()

    def test_reject_external_and_computed_includes(self):
        for directive in ('#include <external.h>', '#include HEADER', '#include "../../outside.h"',
                          '#include "../other/file.h"', '#include "/tmp/header.h"'):
            with self.subTest(directive=directive), self.assertRaises(ValueError):
                write(self.source, directive)
                self.validate()

    def test_reject_redirected_sources(self):
        target = write(self.pr / "other.cpp", "/* source outside batch */")
        self.entry["source"] = "candidates/ui/redirect.cpp"
        try:
            (self.pr / self.entry["source"]).symlink_to(target)
        except OSError:
            self.skipTest("symlinks unavailable")
        with self.assertRaisesRegex(ValueError, "redirected"):
            self.validate()
