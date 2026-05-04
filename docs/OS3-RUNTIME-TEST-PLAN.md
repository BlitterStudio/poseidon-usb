# OS3 Runtime Test Plan

This plan covers the runtime validation that cannot be proven by the Docker
cross-build. Run these tests on a real or emulated AmigaOS 3 setup with MUI and
the filesystem handlers named below installed.

## Prerequisites

- AmigaOS 3.x with MUI and AHI available.
- A Poseidon-compatible OS3 USB hardware driver or test environment.
- A compatible `C:PsdLoadModule` only if `PsdRomTag` reset-resident tests are
  run. This package does not include `PsdLoadModule`.
- `L:fat95` for FAT media.
- `L:AmiCDFS` for CD/DVD media tests.
- `L:NTFileSystem` for NTFS media tests, if NTFS is tested.
- The package from `build/os3/package/Poseidon.lha` or the unpacked
  `build/os3/package/Poseidon/InstallData` tree.

Keep the previous working Poseidon installation available for rollback before
replacing `LIBS:poseidon.library` or `Classes/USB/*.class`.

## Install Smoke Test

### Installer Path

1. Extract `build/os3/package/Poseidon.lha` or copy the unpacked
   `build/os3/package/Poseidon` drawer to the OS3 test system.
2. Double-click `Install_English.info`, or run `Installer` with
   `SCRIPT=Poseidon-Install`.
3. Accept the file-copy prompts for a first-pass install.
4. Leave the optional `C:PsdStackloader` User-Startup entry disabled until
   Trident has saved a valid configuration.
5. Reboot, or fully stop and restart the existing USB stack.

Expected result: the installer copies only source-backed package files, does
not ask for excluded old hardware drivers or Extras, and exits without
requester loops or missing-file errors.

### Manual Path

1. Copy `InstallData/Libs/poseidon.library` to `LIBS:`.
2. Copy `InstallData/Classes/USB/*.class` to `Classes/USB/`.
3. Copy `InstallData/Prefs/Trident` and `Trident.info` to `SYS:Prefs/`.
4. Copy `InstallData/Prefs/Env-Archive/SYS/def_PSD.info` to
   `ENVARC:SYS/`.
5. Copy `InstallData/Prefs/Presets/Poseidon/*.iff` to
   `SYS:Prefs/Presets/Poseidon/`.
6. Copy `InstallData/Storage/DOSDrivers/UMSD*` to `SYS:Storage/DOSDrivers/`
   if manual FAT mounting should be tested.
7. Copy `InstallData/Storage/DOSDrivers/UPAR*` to `SYS:Storage/DOSDrivers/`
   if manual USB printer port tests should be run.
8. Reboot, or fully stop and restart the existing USB stack.

Expected result: the system boots without requester loops, Guru Meditation, or
missing-library requesters.

## Library And Tool Checks

Run these before attaching test devices:

```text
version LIBS:poseidon.library full
C:PsdStackloader
C:PsdDevLister
C:PsdErrorlog
```

Expected result: `poseidon.library` opens as version 4 or newer, stack loader
does not crash, and the lister/error tools can open the library.

## Optional RomTag Checks

Run these only on a rollback-capable test system. `PsdRomTag` changes
reset-resident module state and depends on an externally supplied
`C:PsdLoadModule`.

1. Copy `InstallData/PsdRomTag` and `PsdRomTag.info` to `SYS:Utilities/`.
2. Confirm `C:PsdLoadModule` exists.
3. Double-click `PsdRomTag.info` and choose `Install`.
4. Reboot and confirm Poseidon modules are available early in startup.
5. Run `PsdRomTag` again and choose `Uninstall`, then reboot.

Expected result: without `C:PsdLoadModule`, the script refuses with a clear
requester. With `C:PsdLoadModule`, install and uninstall complete without
leaving stale resident modules after the final reboot.

## Trident Checks

1. Start `SYS:Prefs/Trident`.
2. Confirm the left-side lists render readable device/class/controller names.
3. Open class configuration panes for HID, hub, and massstorage.
4. Save preferences and restart Trident.

Expected result: no garbage list entries, no MUI base/requester crashes, and
saved preferences are visible after restart.

## Class Scan Checks

In Trident, trigger a class rescan or run:

```text
C:AddUSBClasses
C:PsdDevLister
```

Expected result: the source-backed classes load from `Classes/USB/`. Missing
old classes are expected only for historical binaries not built by this repo:
`rtl8150eth.class` and `usbvideo.class`.

## HID And Hub Checks

Test with a simple USB mouse, keyboard, and hub:

1. Attach a hub.
2. Attach a mouse and keyboard through the hub.
3. Move/click/type in Workbench and a Shell.
4. Unplug and replug each device.
5. Check `PsdErrorlog`.

Expected result: hub, bootmouse, bootkeyboard, and HID devices enumerate, input
continues to work after replug, and errors are limited to expected disconnect
messages.

## Massstorage Checks

Test one device at a time and capture `PsdErrorlog` after each case.

| Case | Media | Expected result |
| --- | --- | --- |
| Superfloppy FAT | FAT volume without partition table | volume mounts through `L:fat95` |
| MBR FAT | USB stick with FAT partition | partition mounts through `L:fat95` |
| MBR NTFS | USB stick with NTFS partition | partition is recognized only when `L:NTFileSystem` is installed |
| RDB | Amiga-formatted disk with RDB | RDB partition table is detected and mounted |
| CD/DVD | USB optical drive/media | CDFS path uses `L:AmiCDFS` |
| Bad/unknown MBR | Non-FAT/NTFS or corrupt partition | no bogus FAT/NTFS mount is attempted |

Expected result: FAT/NTFS MBR entries are mounted only when their boot sectors
match the filesystem, RDB media still works, and the class does not reference
AROS `partition.library` on OS3.

## USB Audio Checks

Test with a simple USB Audio Class 1.0 playback device first.

1. Confirm `usbaudio.class` is present in `Classes/USB/`.
2. Attach the USB audio device and run `C:PsdDevLister`.
3. Open Trident and check that the audio class binding is readable.
4. Open AHI preferences and check whether `usbaudio.audio` exposes a usable
   mode.
5. Play short audio through AHI at a conservative sample rate, such as 44100 Hz.
6. Stop playback, unplug the device, and check `PsdErrorlog`.

Expected result: the class binds, the AHI sublibrary is visible to AHI, playback
starts and stops without crashing, and unplug during idle is clean. Playback
while unplugging should be treated as a stress test and may expose runtime bugs.

## USB Printer Checks

Test with a USB printer supported by `printer.class`.

1. Confirm `printer.class` is present in `Classes/USB/`.
2. Confirm `L:port-handler` is installed on the target system.
3. Attach the printer and run `C:PsdDevLister`.
4. Mount the staged `UPAR` DOSDriver or double-click `UPAR.info`.
5. Send a small text print job through `UPAR:`.
6. Stop printing, unplug the printer, and check `PsdErrorlog`.

Expected result: `usbparallel.device` unit 0 opens through `UPAR`, a simple job
is delivered without hanging the port handler, and unplug is reported cleanly.

## AROSX Controller Checks

Test with an Xbox-compatible controller supported by `arosx.class`.

1. Confirm `arosx.class` is present in `Classes/USB/`.
2. Attach the controller and run `C:PsdDevLister`.
3. Open Trident and check the class binding and configuration view.
4. Press buttons and move axes while checking for clean event delivery.
5. Unplug and replug the controller, then check `PsdErrorlog`.

Expected result: the class binds, its embedded `arosx.library` API opens for
clients, controller events continue after replug, and no class requester or MUI
base crashes occur.

## FELSunxi Checks

Test only with suitable Allwinner/Sunxi FEL-mode hardware.

1. Confirm `felsunxi.class` is present in `Classes/USB/`.
2. Attach a FEL-mode device and run `C:PsdDevLister`.
3. Open Trident and check that the binding window can be opened and closed.
4. Release the binding, unplug the device, and check `PsdErrorlog`.

Expected result: the class binds without unresolved helper symbols, the MUI task
opens with the class-local MUI base, and release/unplug cleanup is clean.

## Negative Checks

- Start with `L:fat95` temporarily unavailable and attach a FAT USB stick.
- Start with `L:NTFileSystem` temporarily unavailable and attach NTFS media.
- Start with AHI unavailable or disabled and attach a USB audio device.
- Start with `L:port-handler` temporarily unavailable and mount `UPAR`.
- Remove and reinsert a mounted device.

Expected result: failures are reported cleanly in Trident or `PsdErrorlog`
without leaving stale mounted volumes or crashing the stack.

## Result Notes

Record:

- OS3 version, CPU, memory, and machine/emulator.
- MUI version.
- USB hardware driver used.
- AHI version.
- Filesystem handler versions for fat95, AmiCDFS, and NTFileSystem.
- Port-handler version for printer tests.
- The exact package build date or commit.
- Device vendor/product names from `PsdDevLister`.
- Any `PsdErrorlog` entries after each test.
