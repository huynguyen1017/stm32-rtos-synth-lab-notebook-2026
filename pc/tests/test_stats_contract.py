"""Compile the actual C encoder and test the actual PC decoder."""
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "pc"))
from rtos_stats_reader import decode

class StatsContract(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / "fixture"
            subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                            "-pedantic", "-I" + str(ROOT / "synth/Core/Inc"),
                            str(ROOT / "synth/tests/stats_fixture.c"), "-o", str(exe)], check=True)
            cls.frame = subprocess.check_output([str(exe)])
        cls.expected = (65535,31902,40000,277,3,2880,2,1,4,5,6,3)

    def test_packet(self):
        self.assertEqual(len(self.frame),35)
        self.assertEqual(tuple(next(decode(bytearray(self.frame))).values()), self.expected)

    def test_every_split(self):
        for i in range(1,35):
            b = bytearray(self.frame[:i])
            self.assertEqual(list(decode(b)), [])
            b.extend(self.frame[i:])
            self.assertEqual(tuple(next(decode(b)).values()), self.expected)

    def test_corrupt_and_concatenated(self):
        bad = bytearray(self.frame)
        bad[-1] ^= 1
        self.assertEqual(len(list(decode(bytearray(b"noise") + bad + self.frame * 2))), 2)

if __name__ == "__main__":
    unittest.main()
