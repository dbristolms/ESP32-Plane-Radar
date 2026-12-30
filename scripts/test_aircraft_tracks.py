import os
from pathlib import Path
import subprocess
import unittest


class AircraftTracksTests(unittest.TestCase):
    def test_tracking_and_labels_compile_time_assertions(self):
        project = Path(__file__).resolve().parent.parent
        core = Path(os.environ.get("PLATFORMIO_CORE_DIR", Path.home() / ".platformio"))
        executable = "riscv32-esp-elf-g++" + (".exe" if os.name == "nt" else "")
        compiler = core / "packages" / "toolchain-riscv32-esp" / "bin" / executable
        result = subprocess.run(
            [
                str(compiler), "-std=gnu++17", "-fsyntax-only",
                "-I", str(project / "include"),
                str(project / "test" / "aircraft_tracks.cpp"),
                str(project / "test" / "aircraft_labels.cpp"),
                str(project / "test" / "touch_tap.cpp"),
                str(project / "test" / "quiet_hours.cpp"),
            ],
            capture_output=True,
            text=True,
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
