import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "raspberry_pi"))
from hpca import classify


class ClassificationTests(unittest.TestCase):
    def test_high_confidence_overrides_brightness(self):
        for label in ("pet", "pe", "pp", "ps"):
            self.assertEqual(classify(label, 70, 100, 10), label.upper())

    def test_dark_roi(self):
        self.assertEqual(classify("pp", 69.9, 155, 19), "PET")

    def test_std_boundary(self):
        for label in ("pp", "ps"):
            self.assertEqual(classify(label, 50, 156, 15.5), "PS")
            self.assertEqual(classify(label, 50, 156, 15.51), "PP")

    def test_pe_preserved_for_bright_roi(self):
        self.assertEqual(classify("pe", 60, 160, 12), "PE")

    def test_unresolved_pet(self):
        self.assertEqual(classify("pet", 65, 156, 16), "Unknown")
