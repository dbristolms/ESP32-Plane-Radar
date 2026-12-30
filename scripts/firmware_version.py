from pathlib import Path
import os
import re


def generate_build_version(project_dir, build_dir, bump="patch"):
    counter = Path(project_dir) / "firmware_version.txt"
    previous = counter.read_text(encoding="ascii").strip()
    if re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", previous) is None:
        raise ValueError(f"Invalid firmware version: {counter}")

    major, minor, patch = (int(part) for part in previous.split("."))
    if bump == "major":
        major += 1
        minor = 0
        patch = 0
    elif bump == "minor":
        minor += 1
        patch = 0
    elif bump == "patch":
        patch += 1
        if patch > 9:
            minor += 1
            patch = 0
    else:
        raise ValueError(f"Invalid firmware version bump: {bump!r}")
    version = f"{major}.{minor}.{patch}"
    generated_dir = Path(build_dir) / "generated"
    generated_dir.mkdir(parents=True, exist_ok=True)
    header = generated_dir / "firmware_version.h"
    header.write_text(
        '#pragma once\n\nnamespace config {\n'
        f'constexpr char kFirmwareVersion[] = "{version}";\n'
        '}\n',
        encoding="ascii",
    )
    counter.write_text(f"{version}\n", encoding="ascii")
    return version


if "Import" in globals():
    Import("env")
    env.Append(CPPPATH=[str(Path(env.subst("$BUILD_DIR")) / "generated")])
    if not env.IsCleanTarget() and not env.IsIntegrationDump():
        version = generate_build_version(
            env.subst("$PROJECT_DIR"), env.subst("$BUILD_DIR"),
            os.environ.get("FIRMWARE_VERSION_BUMP", "patch"),
        )
        print(f"Firmware version: {version}")
