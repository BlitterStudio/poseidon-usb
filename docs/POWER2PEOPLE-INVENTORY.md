# Power2People Campaign And Source Inventory

This note records the historical open-source campaign and compares that campaign
scope with the contents of this standalone extraction. It is also the main
provenance checklist for deciding what should be built and packaged here.

Source: <https://power2people.org/projects/poseidon/>  
Checked: 2026-04-29

## Campaign Summary

The Power2People project funded two deliverables:

- Port Poseidon USB to AROS i386, with keyboard, mouse, joystick, and mass
  storage as the reliability targets.
- Release the latest Poseidon USB stack under the AROS Public License.

The page records the project as completed, with Chris Hodges as developer,
AROS as platform, a January 1, 2007 deadline, and $3965 raised toward a
$4000 goal.

The current AROS tree also contains `src/LEGAL`, where Chris Hodges provides
the Poseidon sources and related files in the AROS repository under the AROS
Public License, dated 2009-08-26.

## Attribution Summary

This repo should preserve these credits in releases and generated packages:

- Chris Hodges: original Poseidon author and the developer named by the
  Power2People campaign.
- AROS development team and contributors: public AROS source integration,
  maintenance, and AROS Public License stewardship.
- Power2People donors and organizers: funding and coordination for the AROS
  port and APL release.
- AROS translation team: Trident catalog sources vendored in this repo from the
  AROS Trident translation repository.
- Martin Merz: Mason icon list artwork, credited in Trident catalog text.
- AROS Gorilla icon set contributors: source of the generated `Trident.info`
  Workbench icon imported from the AROS tree.

The package root includes `CREDITS.md`, `LICENSE`, `ACKNOWLEDGEMENTS`, and this
document so downstream users can trace both authorship and release scope.

## Current Extraction Basis

This repo imports the current AROS `rom/usb` tree and selected public headers
from `compiler/include`. It is therefore an inventory of the AROS-integrated
version, not a byte-for-byte reconstruction of the original campaign release.

Imported from AROS commit:

```text
560c8f9cbd674d990ea63973d3424734636a37f1
```

## OS3 Standalone Build Notes

The current standalone OS3 support files are local compatibility glue around
the AROS source import. They include a shared resident startup shim for
`poseidon.library` and linked USB class binaries, plus explicit-base MUI helper
wrappers so class-local `MUIMasterBase` fields are used by object and request
helpers. The package also includes a source-backed Installer script and
generated Workbench icons for the package root. These files are not separate
campaign deliverables, but they are part of making the AROS-released sources
usable outside the full AROS tree.

## Campaign Items Present In This Repo

| Campaign item | Current repo location | Current build status |
| --- | --- | --- |
| `poseidon.library` main code | `src/poseidon/poseidon.library.c` | Builds and stages for OS3 as `InstallData/Libs/poseidon.library` |
| PoPo popup | `src/poseidon/popo.gui.c` | Built into the OS3 `poseidon.library`; runtime testing still needed |
| `PsdErrorlog` | `src/poseidon/shellcommands/PsdErrorlog.c` | Builds for OS3 with `./build_os3.sh` |
| `PsdDevLister` | `src/poseidon/shellcommands/PsdDevLister.c` | Builds for OS3 with `./build_os3.sh` |
| `PsdStackLoader` | `src/poseidon/shellcommands/PsdStackLoader.c` | Builds for OS3 with `./build_os3.sh` |
| `PsdRomTag` helper | `support/os3/PsdRomTag`, `support/os3/PsdRomTag.info.src` | Source-backed package helper stages under `InstallData/`; requires an external compatible `C:PsdLoadModule` because that tool source is not in the AROS import |
| `AddUSBClasses` | `src/poseidon/shellcommands/AddUSBClasses.c` | Builds for OS3 with `./build_os3.sh` |
| `AddUSBHardware` | `src/poseidon/shellcommands/AddUSBHardware.c` | Builds for OS3 with `./build_os3.sh` |
| Trident GUI main code | `src/trident/` | Builds for OS3 with `./build_os3.sh` |
| Trident catalog sources | `src/trident/catalogs/` | Imported from the AROS Trident translation submodule; czech, italian, polish, russian, and spanish catalogs build and stage for OS3 |
| Trident Workbench icon source | `support/icons/trident/Trident.info.src`, `support/icons/trident/Trident.png` | Imported from AROS Gorilla icons; generates and stages `Trident.info` |
| Trident default PSD icon source | `src/trident/icons/def_PSD.info.src`, `src/trident/icons/def_PSD.png` | Generates and stages `def_PSD.info` for OS3 |
| `DRadioTool` | `src/shellapps/DRadioTool.c` | Builds for OS3 with `./build_os3.sh` |
| `PowManTool` | `src/shellapps/PowManTool.c` | Builds for OS3 with `./build_os3.sh` |
| `RocketTool` | `src/shellapps/RocketTool.c` | Builds for OS3 with `./build_os3.sh` |
| `PencamTool` | `src/shellapps/PencamTool.c` | Builds for OS3 with `./build_os3.sh` |
| `SonixCamTool` | `src/shellapps/SonixcamTool.c` | Builds for OS3 with `./build_os3.sh` |
| `UPSTool` | `src/shellapps/UPSTool.c` | Builds for OS3 with `./build_os3.sh` |
| `ps3eye` | `src/guiapps/ps3eye/` | Builds for OS3 with `./build_os3.sh`; AROS-integrated utility not listed on the original campaign page |
| `asixeth.class` | `src/classes/asixeth/` | Builds and stages OS3 `.class` binary |
| `usbaudio.class` | `src/classes/audio/` | Builds and stages OS3 `.class` binary; AHI runtime testing still needed |
| `bluetooth.class` | `src/classes/bluetooth/` | Builds and stages OS3 `.class` binary |
| `bootkeyboard.class` | `src/classes/bootkeyboard/` | Builds and stages OS3 `.class` binary |
| `bootmouse.class` | `src/classes/bootmouse/` | Builds and stages OS3 `.class` binary |
| `camdusbmidi.class` | `src/classes/camdmidi/` | Builds and stages OS3 `.class` binary |
| `cdcacm.class` | `src/classes/cdcacm/` | Builds and stages OS3 `.class` binary |
| `dm9601eth.class` | `src/classes/davicometh/` | Builds and stages OS3 `.class` binary |
| `egalaxtouch.class` | `src/classes/egalaxtouch/` | Builds and stages OS3 `.class` binary |
| `ethwrap.class` | `src/classes/ethwrap/` | Builds and stages OS3 `.class` binary |
| `dfu.class` | `src/classes/dfu/` | Builds and stages OS3 `.class` binary |
| `hid.class` | `src/classes/hid/` | Builds and stages OS3 `.class` binary |
| `hub.class` | `src/classes/hub/` | Builds and stages OS3 `.class` binary |
| `massstorage.class` | `src/classes/massstorage/` | Builds and stages OS3 `.class` binary; OS3 uses native RDB and MBR/EBR scanning instead of AROS `partition.library`, OS3 defaults use `L:fat95`, `L:AmiCDFS`, and `L:NTFileSystem`, and `Storage/DOSDrivers/UMSD` plus generated `UMSD.info` are staged |
| `palmpda.class` | `src/classes/palmpda/` | Builds and stages OS3 `.class` binary |
| `pegasus.class` | `src/classes/pegasuseth/` | Builds and stages OS3 `.class` binary |
| `printer.class` | `src/classes/printer/` | Builds and stages OS3 `.class` binary; source-backed `Storage/DOSDrivers/UPAR` plus generated `UPAR.info` are staged for `usbparallel.device` |
| `ptp.class` | `src/classes/ptp/` | Builds and stages OS3 `.class` binary |
| `rawwrap.class` | `src/classes/rawwrap/` | Builds and stages OS3 `.class` binary |
| `serialcp210x.class` | `src/classes/serialcp210x/` | Builds and stages OS3 `.class` binary |
| `serialpl2303.class` | `src/classes/serialpl2303/` | Builds and stages OS3 `.class` binary |
| `stir4200.class` | `src/classes/stir4200/` | Builds and stages OS3 `.class` binary |
| `pciusb.device` OHCI/UHCI/EHCI | `src/pciusb/` | Imported in AROS form; retained source-only for OS3 because it depends on AROS HIDD/OOP PCI infrastructure |
| Main USB include files | `include/` | Imported and used by generated SDK |
| Autodocs | `src/docs/` | Imported |

## Not Present Or Not Identified

| Campaign exclusion or note | Current repo status |
| --- | --- |
| `UproarTool` | Not present; campaign page says it was obsolete |
| Keyfile generation code | Not identified as standalone generation code |
| Highway/Subway/Algor/Deneb driver source | Not present in this extraction |
| Online bug reporting/updating access code | Not identified as standalone access code; some update/status references remain in Trident/Poseidon code |
| MorphOS `input.device` source | Not present |
| Full Bluetooth stack | Not present; `bluetooth.class` is present as a USB HCI class |
| Full IrDA stack | Not present; `stir4200.class` is present as an IrDA USB interface class |
| MorphOS `query.library` / `mount.library` handling | Not identified in the AROS-integrated source |

## Provenance Review Items

The current AROS import is newer than the original campaign page, so some
items do not line up exactly with the 2006-era included/excluded list:

- `src/trident/MasonIcons/` contains icon/image assets. The campaign page
  originally excluded Martin Merz graphic icons and said replacements would be
  used. The current imported Trident catalog text credits Mason Icons as
  courtesy of Martin Merz. Keep that credit visible and re-check provenance
  before using those assets outside an AROS-source-derived package.
- `src/classes/massstorage/` contains automounting and filesystem loading code.
  The campaign page originally excluded mass-storage automounting and LoadSeg
  code. Treat this as a provenance check item before shipping that class
  outside an AROS-source-derived package.

## Additional AROS-Integrated Code

These items are present in the current AROS tree but are not listed on the
Power2People campaign page:

- `src/classes/arosx/` builds and stages an OS3 `.class` binary.
- `src/classes/cdceth/` builds and stages an OS3 `.class` binary.
- `src/classes/felsunxi/` builds and stages an OS3 `.class` binary.
- `src/classes/hubss/` builds and stages an OS3 `.class` binary.
- `src/classes/moschipeth/` builds and stages an OS3 `.class` binary.
- `src/classes/rndis/` builds and stages an OS3 `.class` binary.
- `src/classes/simplemidi/` builds and stages an OS3 `.class` binary.
- `src/pcixhci/` is retained source-only for OS3 because it depends on AROS
  HIDD/OOP PCI infrastructure.
- `src/vusbhc/` is retained source-only for OS3 because it depends on AROS
  hosted `hostlib.resource` and a host `libusb.so`.
- `include/hardware/usb/xhci.h`

## Maintenance Checklist

When syncing from AROS again:

- Record the new AROS commit in `README.md` and this document.
- Re-run the inventory against `src/` and `include/`.
- Re-run `./build_os3.sh`.
- Re-check any campaign-excluded or provenance-sensitive areas before adding
  packaging targets.
