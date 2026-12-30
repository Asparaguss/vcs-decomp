"""Small invented MIPS examples exercise the same binder as the public replay."""
from pathlib import Path
import struct
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import candidate
sys.path.insert(0, str(candidate.VERIFY / 'kit' / candidate.TOOLS))
import linkage
import objects


def words(*items):
    return struct.pack('<' + 'I' * len(items), *items)


def fixture(text, binary, relocations=(), fixes=(), **bindings):
    base = objects.BASE
    ref = SimpleNamespace(text=text, fixes=dict(fixes), ordinal={p: i for i, (p, _) in enumerate(fixes)},
                          segments=[(0, 0, 0, 0, 0, 0x2000), (0, 0, 0x2000, 0, 0, 0x1000)],
                          gp=0x2100)
    row = dict(address=hex(base), size=len(text), symbol='example',
               bindings={k: hex(base + v) if v is not None else None for k, v in bindings.items()})
    return ref, row, objects.Function('example', binary, relocations, '.text', 0)


class Compare(unittest.TestCase):
    def test_exit_codes_are_fail_closed(self):
        linked = dict(status='LINKED_MATCH')
        self.assertEqual(candidate.exit_code([linked, linked]), 0)
        for state in ('OBJECT_MATCH', 'INCOMPLETE'):
            self.assertEqual(candidate.exit_code([linked, dict(status=state)]), 2)
        self.assertEqual(candidate.exit_code([linked, dict(status='MISMATCH')]), 1)
        self.assertEqual(candidate.exit_code([]), 2)

    def grade(self, *args, **kwargs):
        return candidate.inspect_body(objects, *fixture(*args, **kwargs))

    def test_return_and_delay_slot_are_both_required(self):
        full = words(0x03e00008, 0)
        self.assertEqual(self.grade(full, full)['status'], 'OBJECT_MATCH')
        self.assertEqual(self.grade(full, full[:4])['status'], 'MISMATCH')

    def test_same_jump_site_wrong_target(self):
        data = (words(0x0c000040), words(0x0c000000), ((0, 4, 'callee'),), ((0, 4),))
        self.assertEqual(self.grade(*data, callee=0x100)['status'], 'OBJECT_MATCH')
        self.assertEqual(self.grade(*data, callee=0x104)['reason'], 'jump target')
        self.assertEqual(self.grade(*data, callee=None)['status'], 'INCOMPLETE')
        self.assertEqual(self.grade(*data)['status'], 'INCOMPLETE')

    def test_different_opcode_at_same_resolved_jump(self):
        grade = self.grade(words(0x0c000040), words(0x08000000), ((0, 4, 'callee'),),
                           ((0, 4),), callee=0x100)
        self.assertEqual(grade['status'], 'MISMATCH')
        self.assertEqual(grade['comparison']['first_difference'], 3)

    def test_negative_gp_displacement_and_wrong_global(self):
        data = (words(0x8f82fffc), words(0x8f820000), ((0, 7, 'field'),))
        self.assertEqual(self.grade(*data, field=0x20fc)['status'], 'OBJECT_MATCH')
        self.assertEqual(self.grade(*data, field=0x20f8)['reason'], 'wrong GP target')
        self.assertEqual(self.grade(*data, field=None)['status'], 'INCOMPLETE')

    def test_hi_lo_pair_target_order_and_missing_fixup(self):
        text = words(0x3c020000, 0x24420024)
        raw = words(0x3c020000, 0x24420000)
        sites = ((0, 5, 'data'), (4, 6, 'data'))
        fixes = ((0, 0x10005), (4, 0x10006))
        self.assertEqual(self.grade(text, raw, sites, fixes, data=0x2024)['status'], 'OBJECT_MATCH')
        self.assertEqual(self.grade(text, raw, sites, fixes, data=0x2028)['reason'], 'HI/LO target')
        self.assertEqual(self.grade(text, raw, sites, fixes[::-1], data=0x2024)['reason'], 'PRX record order')
        self.assertEqual(self.grade(text, raw, sites[:1], fixes, data=0x2024)['status'], 'MISMATCH')

    def test_unverified_extent_or_assembly_stops_before_compilation(self):
        row = dict(address=hex(objects.BASE), size=4, assembly='none')
        self.assertTrue(candidate.eligibility(row, {}))
        self.assertTrue(candidate.eligibility(row, {objects.BASE: 8}))
        for assembly in ('instructions', 'barrier'):
            self.assertTrue(candidate.eligibility(dict(row, assembly=assembly), {objects.BASE: 4}))

    def test_both_emissions_and_exact_member_inventory(self):
        ref, row, fn = fixture(words(0), words(0))
        def object_for(item):
            # The diagnostic LLD adapter emits a different ELF flag from SNC.
            # Build synthetic fixtures in memory only, without any real SNC object.
            data = bytearray(linkage.relocatable({item.name: item}))
            struct.pack_into('<I', data, 36, 0x10a23001)
            return bytes(data)
        first = object_for(fn)
        other = object_for(objects.Function(fn.name, words(1), (), '.text', 0))
        grades, _ = candidate.inspect_pair(objects, ref, [row], [first, first])
        self.assertEqual(grades[0]['status'], 'OBJECT_MATCH')
        with self.assertRaisesRegex(ValueError, 'Repeated objects differ'):
            candidate.inspect_pair(objects, ref, [row], [first, other])
        with self.assertRaisesRegex(ValueError, 'Emitted symbols differ'):
            candidate.inspect_pair(objects, ref, [dict(row, symbol='missing')], [first, first])

    def test_link_evidence_must_repeat(self):
        ref, row, fn = fixture(words(0), words(0))
        fake = Mock()
        fake.link.return_value = {'words_compared': 1}
        fake.objdiff_exact.side_effect = [{'normalized_exact': 1, 'output': k} for k in ('a', 'b')]
        with tempfile.TemporaryDirectory() as dest:
            for n in ('1', '2'):
                (Path(dest) / n).mkdir()
            with self.assertRaisesRegex(ValueError, 'evidence differs'):
                candidate.link_pair(ref, fake, [row], [{'example': fn}] * 2, Path(dest))
        self.assertEqual([call.args[-1] for call in fake.link.call_args_list],
                         [0x08804000, 0x0880c000] * 2)
        self.assertEqual(fake.objdiff_exact.call_count, 2)
