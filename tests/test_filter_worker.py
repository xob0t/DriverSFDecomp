"""Exercise E4 name repair with a private two-function database."""
from contextlib import redirect_stdout
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import fix_audit_campaign_e4 as campaign


class FilterWorkerTests(unittest.TestCase):
    def test_import_and_replay(self):
        name = "RenderQueue_FilterRange"
        dispatcher = dict(rva="0x7BC0C0", name=name, signature="dispatcher")
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            for subdir in ("symbols", "types/include", "work/campaign_e", "bindings"):
                (root / subdir).mkdir(parents=True)
            for stem in ("symbols/fields", "symbols/globals", "symbols/vtables", "bindings/lua"):
                (root / (stem + ".jsonl")).touch()
            (root / "work/campaign_e/audit_e4_3_findings.json").write_text("{}")
            path = root / "symbols/functions.jsonl"
            with patch.object(campaign, "REPO", root), redirect_stdout(io.StringIO()):
                for original in ("bc5460", name, name + "_00BC5460"):
                    with self.subTest(original=original):
                        row = dict(rva="0x7C5460", name=original, aliases=["bc5460", name])
                        campaign.write_jsonl(path, [dispatcher, row])
                        campaign.main()
                        first = campaign.load_jsonl(path)
                        self.assertEqual(first[0], dispatcher)
                        self.assertEqual(first[1]["aliases"], ["bc5460"])
                        self.assertEqual(first[1]["name"], name + "_00BC5460")
                        self.assertIn(name + "_00BC5460(", first[1]["signature"])
                        campaign.main()
                        self.assertEqual(campaign.load_jsonl(path), first)


if __name__ == "__main__":
    unittest.main()
