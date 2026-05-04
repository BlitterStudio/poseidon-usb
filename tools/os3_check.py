#!/usr/bin/env python3
# SPDX-License-Identifier: APL-1.1
"""Sanity-check the standalone OS3 build and package outputs."""

from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path


REQUIRED_CLASSES = {
    "arosx.class",
    "asixeth.class",
    "bluetooth.class",
    "bootkeyboard.class",
    "bootmouse.class",
    "camdusbmidi.class",
    "cdcacm.class",
    "cdceth.class",
    "dfu.class",
    "dm9601eth.class",
    "egalaxtouch.class",
    "ethwrap.class",
    "felsunxi.class",
    "hid.class",
    "hub.class",
    "hubss.class",
    "massstorage.class",
    "moschipeth.class",
    "palmpda.class",
    "pegasus.class",
    "printer.class",
    "ptp.class",
    "rawwrap.class",
    "rndis.class",
    "serialcp210x.class",
    "serialpl2303.class",
    "simplemidi.class",
    "stir4200.class",
    "usbaudio.class",
}

REQUIRED_MANIFEST_ENTRIES = {
    "InstallData.info",
    "InstallData/Libs/poseidon.library",
    "InstallData/Prefs/Trident",
    "InstallData/Prefs/Trident.info",
    "InstallData/Prefs/Env-Archive/SYS/def_PSD.info",
    "InstallData/Prefs/Presets/Poseidon/Connect.iff",
    "InstallData/Prefs/Presets/Poseidon/Disconnect.iff",
    "InstallData/PsdRomTag",
    "InstallData/PsdRomTag.info",
    "InstallData/PsdStackloader",
    "InstallData/Storage/DOSDrivers/UMSD",
    "InstallData/Storage/DOSDrivers/UMSD.info",
    "InstallData/Storage/DOSDrivers/UPAR",
    "InstallData/Storage/DOSDrivers/UPAR.info",
    "InstallData/Tools/AddUSBClasses",
    "InstallData/Tools/AddUSBHardware",
    "InstallData/Tools/DRadioTool",
    "InstallData/Tools/PencamTool",
    "InstallData/Tools/PowManTool",
    "InstallData/Tools/PsdDevLister",
    "InstallData/Tools/PsdErrorlog",
    "InstallData/Tools/RocketTool",
    "InstallData/Tools/SonixcamTool",
    "InstallData/Tools/UPSTool",
    "InstallData/Tools/ps3eye",
    "Install_English.info",
    "Poseidon-Install",
    "InstallData/Locale/Catalogs/czech/System/Prefs/Trident.catalog",
    "InstallData/Locale/Catalogs/italian/System/Prefs/Trident.catalog",
    "InstallData/Locale/Catalogs/polish/System/Prefs/Trident.catalog",
    "InstallData/Locale/Catalogs/russian/System/Prefs/Trident.catalog",
    "InstallData/Locale/Catalogs/spanish/System/Prefs/Trident.catalog",
}

REQUIRED_MASSSTORAGE_STRINGS = (
    b"L:fat95",
    b"L:AmiCDFS",
    b"L:NTFileSystem",
    b"Mounted MBR partition table entries.",
    b"Found RDB partition table.",
)

FORBIDDEN_MASSSTORAGE_STRINGS = (
    b"partition.library",
)

REQUIRED_USBAUDIO_STRINGS = (
    b"usbaudio.audio",
    b"Unable to open AHI device",
    b"Settings for the usbaudio.class",
)

REQUIRED_INSTALL_ICON_STRINGS = (
    b"Installer",
    b"APPNAME=Poseidon",
    b"SCRIPT=Poseidon-Install",
    b"LANGUAGE=english",
)

REQUIRED_INSTALLER_STRINGS = (
    "Original Poseidon author: Chris Hodges.",
    "Public source upstream: AROS development team.",
    "SYS:Classes/USB",
    "C:PsdStackloader",
    "SYS:Prefs/Trident",
    "SYS:Documentation/Poseidon",
)

FORBIDDEN_INSTALLER_STRINGS = (
    "PsdRestart",
    "PdaTransfer",
    "pdalink.library",
    "Libs/VHI",
    "Devs/USBHardware",
    "denebdmausb",
    "subwayusb",
    "highwayusb",
    "algorusb",
)


def fail(message: str) -> None:
    raise SystemExit(f"error: {message}")


def run(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        args,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        check=False,
    )


def require_file(path: Path) -> None:
    if not path.is_file():
        fail(f"missing required file: {path}")
    if path.stat().st_size == 0:
        fail(f"required file is empty: {path}")


def read_manifest(package_root: Path) -> set[str]:
    manifest_path = package_root / "MANIFEST.txt"
    require_file(manifest_path)
    return {
        line.strip()
        for line in manifest_path.read_text(encoding="utf-8").splitlines()
        if line.strip()
    }


def actual_package_files(package_root: Path) -> set[str]:
    result: set[str] = set()
    for path in package_root.rglob("*"):
        if path.is_file() and path.name != "MANIFEST.txt":
            result.add(path.relative_to(package_root).as_posix())
    return result


def check_manifest(package_root: Path) -> None:
    manifest = read_manifest(package_root)
    actual = actual_package_files(package_root)

    missing_from_manifest = actual - manifest
    stale_in_manifest = manifest - actual
    if missing_from_manifest or stale_in_manifest:
        details: list[str] = []
        if missing_from_manifest:
            details.append(
                "missing from MANIFEST.txt:\n  "
                + "\n  ".join(sorted(missing_from_manifest)[:20])
            )
        if stale_in_manifest:
            details.append(
                "stale in MANIFEST.txt:\n  "
                + "\n  ".join(sorted(stale_in_manifest)[:20])
            )
        fail("package manifest does not match package tree:\n" + "\n".join(details))

    missing_required = REQUIRED_MANIFEST_ENTRIES - manifest
    if missing_required:
        fail(
            "package manifest is missing required entries:\n  "
            + "\n  ".join(sorted(missing_required))
        )

    class_entries = {
        Path(entry).name
        for entry in manifest
        if entry.startswith("InstallData/Classes/USB/")
    }
    missing_classes = REQUIRED_CLASSES - class_entries
    if missing_classes:
        fail("package is missing required USB classes:\n  " + "\n  ".join(sorted(missing_classes)))

    if len(class_entries) < len(REQUIRED_CLASSES):
        fail(f"package contains only {len(class_entries)} USB classes")


def check_unresolved_symbols(build_dir: Path, nm: str) -> None:
    unstripped = sorted(build_dir.rglob("*.unstripped"))
    if not unstripped:
        fail(f"no unstripped binaries found under {build_dir}")

    unresolved: list[str] = []
    for path in unstripped:
        proc = run([nm, "-u", str(path)])
        if proc.returncode:
            fail(f"{nm} failed for {path}:\n{proc.stderr.strip()}")
        if proc.stdout.strip():
            unresolved.append(f"{path}:\n{proc.stdout.rstrip()}")

    if unresolved:
        fail("unresolved symbols found:\n" + "\n\n".join(unresolved))


def check_archive(archive: Path, lha: str) -> None:
    require_file(archive)
    proc = run([lha, "t", str(archive)])
    if proc.returncode:
        fail(f"{lha} test failed for {archive}:\n{proc.stderr.strip() or proc.stdout.strip()}")


def check_massstorage_strings(build_dir: Path) -> None:
    massstorage = build_dir / "Classes" / "USB" / "massstorage.class"
    require_file(massstorage)
    data = massstorage.read_bytes()

    missing = [text.decode("ascii") for text in REQUIRED_MASSSTORAGE_STRINGS if text not in data]
    if missing:
        fail("massstorage.class is missing expected OS3 strings:\n  " + "\n  ".join(missing))

    forbidden = [text.decode("ascii") for text in FORBIDDEN_MASSSTORAGE_STRINGS if text in data]
    if forbidden:
        fail("massstorage.class contains forbidden AROS-only strings:\n  " + "\n  ".join(forbidden))


def check_usbaudio_strings(build_dir: Path) -> None:
    usbaudio = build_dir / "Classes" / "USB" / "usbaudio.class"
    require_file(usbaudio)
    data = usbaudio.read_bytes()

    missing = [text.decode("ascii") for text in REQUIRED_USBAUDIO_STRINGS if text not in data]
    if missing:
        fail("usbaudio.class is missing expected OS3/AHI strings:\n  " + "\n  ".join(missing))


def check_installer(package_root: Path) -> None:
    installer = package_root / "Poseidon-Install"
    icon = package_root / "Install_English.info"
    installdata_icon = package_root / "InstallData.info"
    require_file(installer)
    require_file(icon)
    require_file(installdata_icon)

    text = installer.read_text(encoding="utf-8")
    missing_text = [item for item in REQUIRED_INSTALLER_STRINGS if item not in text]
    if missing_text:
        fail("installer script is missing expected text:\n  " + "\n  ".join(missing_text))

    forbidden_text = [item for item in FORBIDDEN_INSTALLER_STRINGS if item in text]
    if forbidden_text:
        fail("installer script references excluded old package artifacts:\n  " + "\n  ".join(forbidden_text))

    icon_data = icon.read_bytes()
    missing_icon = [
        item.decode("ascii") for item in REQUIRED_INSTALL_ICON_STRINGS if item not in icon_data
    ]
    if missing_icon:
        fail("Install_English.info is missing expected tooltypes:\n  " + "\n  ".join(missing_icon))


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=Path("build/os3"))
    parser.add_argument("--nm", default="m68k-amigaos-nm")
    parser.add_argument("--lha", default="lha")
    args = parser.parse_args(argv)

    build_dir = args.build_dir
    package_root = build_dir / "package" / "Poseidon"
    archive = build_dir / "package" / "Poseidon.lha"

    require_file(build_dir / "Libs" / "poseidon.library")
    require_file(build_dir / "Prefs" / "Trident")
    require_file(build_dir / "Prefs" / "Trident.info")

    check_manifest(package_root)
    print("ok: package manifest matches the package tree")

    check_unresolved_symbols(build_dir, args.nm)
    print("ok: all unstripped OS3 binaries have no unresolved symbols")

    check_archive(archive, args.lha)
    print("ok: package archive passes lha integrity test")

    check_massstorage_strings(build_dir)
    print("ok: massstorage OS3 runtime string checks passed")

    check_usbaudio_strings(build_dir)
    print("ok: usbaudio OS3/AHI string checks passed")

    check_installer(package_root)
    print("ok: source-backed Installer package checks passed")

    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
