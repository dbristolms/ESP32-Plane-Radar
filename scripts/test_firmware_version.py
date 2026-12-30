from pathlib import Path
import tempfile
import unittest

from firmware_version import generate_build_version


class FirmwareVersionTests(unittest.TestCase):
    def test_successive_builds_embed_increasing_versions(self):
        with tempfile.TemporaryDirectory() as directory:
            project = Path(directory)
            counter = project / "firmware_version.txt"
            counter.write_text("1.0.0\n", encoding="ascii")
            build = project / "build"

            for expected in ("1.0.1", "1.0.2"):
                self.assertEqual(generate_build_version(project, build), expected)
                self.assertEqual(counter.read_text(encoding="ascii"), f"{expected}\n")
                header = (build / "generated" / "firmware_version.h").read_text()
                self.assertIn(f'kFirmwareVersion[] = "{expected}";', header)

    def test_cleaning_build_directory_does_not_reset_counter(self):
        with tempfile.TemporaryDirectory() as directory:
            project = Path(directory)
            (project / "firmware_version.txt").write_text("1.0.8\n", encoding="ascii")
            with tempfile.TemporaryDirectory(dir=project) as build:
                self.assertEqual(generate_build_version(project, build), "1.0.9")
            self.assertEqual(
                generate_build_version(project, project / "build"), "1.1.0"
            )

    def test_explicit_change_levels_reset_lower_components(self):
        with tempfile.TemporaryDirectory() as directory:
            project = Path(directory)
            counter = project / "firmware_version.txt"
            for previous, bump, expected in (
                ("1.0.3", "minor", "1.1.0"),
                ("1.9.9", "minor", "1.10.0"),
                ("1.4.7", "major", "2.0.0"),
            ):
                with self.subTest(bump=bump, previous=previous):
                    counter.write_text(previous, encoding="ascii")
                    self.assertEqual(
                        generate_build_version(project, project / "build", bump),
                        expected,
                    )
                    self.assertEqual(counter.read_text().strip(), expected)

    def test_invalid_change_level_does_not_change_version(self):
        with tempfile.TemporaryDirectory() as directory:
            project = Path(directory)
            counter = project / "firmware_version.txt"
            counter.write_text("1.0.0\n", encoding="ascii")
            with self.assertRaises(ValueError):
                generate_build_version(project, project / "build", "automatic")
            self.assertEqual(counter.read_text(), "1.0.0\n")
            self.assertFalse((project / "build").exists())

    def test_invalid_counter_fails_without_creating_header(self):
        with tempfile.TemporaryDirectory() as directory:
            project = Path(directory)
            counter = project / "firmware_version.txt"
            for invalid in ("", "2", "-1.0.0", "1.2", "1.0.0.1", "abc"):
                with self.subTest(counter=invalid):
                    counter.write_text(invalid, encoding="ascii")
                    with self.assertRaises(ValueError):
                        generate_build_version(project, project / "build")
                    self.assertEqual(counter.read_text(encoding="ascii"), invalid)
                    self.assertFalse((project / "build").exists())


if __name__ == "__main__":
    unittest.main()
