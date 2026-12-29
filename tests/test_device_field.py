"""Regression tests for the duplicate TU-35 wrapper and field names."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from integrate_campaign_d import merge_rec, reconcile_device_field


class DeviceFieldTests(unittest.TestCase):
    def setUp(self):
        self.row = dict(build="pc-1.04", kind="global", va="0x019B0CD4",
                        name="g_D3D9Device", type="void *", status="confirmed-static",
                        aliases=["legacy"], evidence={"static": ["slot"], "runtime": ["prior"]})

    def test_reimport(self):
        field = reconcile_device_field(self.row)
        self.assertEqual(field["name"], "g_D3D9Device_device")
        self.assertEqual(field["type"], "void *")
        self.assertEqual(field["aliases"], ["legacy"])
        self.assertEqual(field["evidence"]["runtime"], ["prior"])
        self.assertEqual(field["evidence"]["static"][0], "slot")
        self.assertEqual(self.row["evidence"]["static"], ["slot"])
        self.assertEqual(reconcile_device_field(field), field)
        for a, b in ((field, self.row), (self.row, field)):
            self.assertEqual(reconcile_device_field(merge_rec(a, b)), field)

    def test_distinct_name_and_evidence_survive(self):
        other = dict(self.row, name="independent", aliases=["g_D3D9Device", "legacy"])
        field = reconcile_device_field(other)
        self.assertEqual(field["name"], "independent")
        self.assertEqual(field["aliases"], ["legacy"])
        self.assertEqual(other["aliases"], ["g_D3D9Device", "legacy"])

    def test_scoped_to_pointer_record(self):
        for update in (dict(va="0x019B0CD0"), dict(build="other"),
                       dict(kind="function"), dict(name="independent")):
            row = dict(self.row, **update)
            self.assertEqual(reconcile_device_field(row), row)


if __name__ == "__main__":
    unittest.main()
