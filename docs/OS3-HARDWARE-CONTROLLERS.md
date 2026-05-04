# OS3 Hardware Controller Status

This repo intentionally does not package the old Poseidon V4.4 E3B hardware
drivers. The old `algorusb.device`, `deneb*.device`, `highwayusb.device`, and
`subwayusb.device` binaries were not open-sourced with the AROS Poseidon import.

The current AROS source tree does include USB hardware-controller code, but it is
not an OS3 drop-in replacement for those drivers.

## AROS PCI Controllers

`src/pciusb/` builds the AROS `pciusb.device` module for OHCI, UHCI, and EHCI
controllers.

`src/pcixhci/` builds the AROS `pcixhci.device` module for xHCI controllers.

Both modules are tied to AROS' hardware abstraction:

- `oop.library` and OOP method dispatch
- PCI HIDD classes from `<hidd/pci.h>`, `<hidd/usb.h>`, and related headers
- AROS bootloader/log-resource integration
- AROS PCI memory mapping, DMA translation, interrupt, and device-ownership APIs

The m68k OS3 sacredbanana toolchain does not provide that HIDD/OOP runtime or an
OS3 PCI backend with matching semantics. Building these as real OS3
`Devs/USBHardware/*.device` binaries would require a new OS3 PCI abstraction
layer, not just compile fixes. Possible future backends include OpenPCI,
Prometheus, Mediator, or board-specific APIs, but each would need hardware
access, DMA mapping, interrupt handling, and sustained runtime testing.

## AROS Hosted Virtual Controller

`src/vusbhc/` builds the AROS `vusbhci.device` module. It is a hosted virtual USB
controller that opens `hostlib.resource`, dynamically loads `libusb.so`, and uses
libusb hotplug and transfer APIs.

That makes it useful for AROS hosted environments, but not for a classic OS3
package. OS3 does not provide AROS `hostlib.resource`, and a normal AmigaOS 3
installation does not have a POSIX shared-object `libusb.so` bridge.

## Packaging Decision

For the OS3 package target:

- keep `src/pciusb/`, `src/pcixhci/`, and `src/vusbhc/` in the repo
- keep them in upstream sync coverage
- do not build or stage them under `InstallData/Devs/USBHardware`
- do not copy old closed-source V4.4 hardware-driver binaries into this repo

The practical OS3 path is to run the source-backed Poseidon library, Trident,
tools, and classes with an existing legally distributed OS3 USB hardware driver,
then treat native open-source OS3 controller support as a separate porting
project.
