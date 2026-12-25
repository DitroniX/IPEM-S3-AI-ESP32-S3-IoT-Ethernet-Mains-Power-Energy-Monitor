"""Regression checks for the documentation UTF-8 publication gate."""
import importlib.util
from pathlib import Path
import tempfile
import unittest

directory = Path(__file__).resolve().parent
checker = directory / "check-text-encoding.py"
if not checker.exists():
    checker = directory / "check_text_encoding.py"
spec = importlib.util.spec_from_file_location("encoding_check", checker)
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class EncodingTests(unittest.TestCase):
    def test_valid_unicode(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "page.md"
            path.write_text("Mode \u2014 Basics; pins 1\u20132; links \u00b7 caf\u00e9; 2 \u00d7 32 bits", encoding="utf-8")
            self.assertEqual(module.scan(path), (1, []))

    def test_damaged_punctuation(self):
        for original in ("\u2014", "\u2013", "\u00b7", "\u00d7"):
            with self.subTest(original=original), tempfile.TemporaryDirectory() as tmp:
                path = Path(tmp) / "page.md"
                path.write_text(original.encode("utf-8").decode("cp1252"), encoding="utf-8")
                self.assertTrue(module.scan(path)[1])

    def test_non_utf8(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "page.md"
            path.write_bytes(b"bad \xff text")
            self.assertTrue(module.scan(path)[1])

    def test_html_entities(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "page.html"
            path.write_text("&#194;" + "&middot;", encoding="utf-8")
            self.assertTrue(module.scan(path)[1])


if __name__ == "__main__":
    unittest.main()
