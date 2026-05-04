#!/usr/bin/env python3
# SPDX-License-Identifier: APL-1.1
"""Generate SFD files from AROS genmodule .conf function lists."""

from __future__ import annotations

import re
import sys
from pathlib import Path


MODULES = {
    "poseidon": {
        "id": "$Id: poseidon_lib.sfd generated from AROS poseidon.conf $",
        "base": "_PsdBase",
        "libname": "poseidon.library",
        "includes": [
            "<exec/types.h>",
            "<exec/lists.h>",
            "<exec/interrupts.h>",
            "<exec/semaphores.h>",
            "<exec/devices.h>",
            "<exec/io.h>",
            "<exec/ports.h>",
            "<utility/utility.h>",
            "<devices/timer.h>",
            "<libraries/poseidon.h>",
        ],
        "varargs": {
            "psdGetAttrsA": "LONG psdGetAttrs(ULONG type, APTR psdstruct, ULONG tag1, ...) (d0,a0,a1)",
            "psdSetAttrsA": "LONG psdSetAttrs(ULONG type, APTR psdstruct, ULONG tag1, ...) (d0,a0,a1)",
            "psdAddErrorMsgA": "APTR psdAddErrorMsg(UWORD level, STRPTR origin, STRPTR fmtstr, ...) (d0,a0,a1,a2)",
            "psdSafeRawDoFmtA": "VOID psdSafeRawDoFmt(STRPTR buf, ULONG len, STRPTR fmtstr, ...) (a0,d0,a1,a2)",
            "psdFindDeviceA": "APTR psdFindDevice(APTR pd, ULONG tag1, ...) (a0,a1)",
            "psdClaimAppBindingA": "APTR psdClaimAppBinding(ULONG tag1, ...) (a1)",
            "psdFindInterfaceA": "APTR psdFindInterface(APTR pd, APTR pif, ULONG tag1, ...) (a0,a2,a1)",
            "psdFindEndpointA": "APTR psdFindEndpoint(APTR pif, APTR pep, ULONG tag1, ...) (a0,a2,a1)",
            "psdCopyStrFmtA": "STRPTR psdCopyStrFmt(STRPTR fmtstr, ...) (a0,a1)",
            "psdOpenStreamA": "APTR psdOpenStream(APTR pep, ULONG tag1, ...) (a0,a1)",
            "psdHubClaimAppBindingA": "APTR psdHubClaimAppBinding(ULONG tag1, ...) (a1)",
            "psdFindDescriptorA": "APTR psdFindDescriptor(APTR pd, APTR pdd, ULONG tag1, ...) (a0,a2,a1)",
            "psdDoHubMethodA": "IPTR psdDoHubMethod(APTR pd, ULONG methodid, ...) (a0,d0,a1)",
            "psdAllocRTIsoHandlerA": "APTR psdAllocRTIsoHandler(APTR pep, ULONG tag1, ...) (a0,a1)",
        },
    },
    "usbclass": {
        "id": "$Id: usbclass_lib.sfd generated from AROS usbclass.conf $",
        "base": "_UsbClsBase",
        "libname": "usbclass.library",
        "includes": [
            "<exec/types.h>",
            "<exec/lists.h>",
            "<exec/semaphores.h>",
            "<exec/devices.h>",
            "<exec/io.h>",
            "<exec/ports.h>",
            "<utility/utility.h>",
            "<devices/timer.h>",
            "<libraries/poseidon.h>",
            "<libraries/usbclass.h>",
        ],
        "varargs": {
            "usbGetAttrsA": "LONG usbGetAttrs(ULONG type, APTR usbstruct, ULONG tag1, ...) (d0,a0,a1)",
            "usbSetAttrsA": "LONG usbSetAttrs(ULONG type, APTR usbstruct, ULONG tag1, ...) (d0,a0,a1)",
            "usbDoMethodA": "SIPTR usbDoMethod(ULONG methodid, ...) (d0,a1)",
        },
    },
}


def normalize_function_line(line: str) -> str:
    line = line.strip().rstrip(";")
    line = line.replace("__stackparm", "")
    line = line.replace("CONST_STRPTR", "STRPTR")
    line = line.replace("RAWARG", "APTR")
    line = re.sub(r"([,(])([AD][0-7])", lambda m: m.group(1) + m.group(2).lower(), line)
    line = re.sub(r"\s+", " ", line)
    return line


def function_name(line: str) -> str | None:
    match = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*\(", line)
    return match.group(1) if match else None


def function_lines(conf: Path) -> list[str]:
    in_function_list = False
    lines: list[str] = []

    for raw in conf.read_text(encoding="utf-8", errors="replace").splitlines():
        stripped = raw.strip()
        if stripped == "##begin functionlist":
            in_function_list = True
            continue
        if stripped == "##end functionlist":
            break
        if not in_function_list or not stripped or stripped.startswith("#"):
            continue
        lines.append(normalize_function_line(stripped))

    if not lines:
        raise SystemExit(f"No function list found in {conf}")
    return lines


def generate(module: str, conf: Path, output: Path) -> None:
    meta = MODULES[module]
    varargs = meta["varargs"]

    out: list[str] = [
        f"==id {meta['id']}",
        f"==base {meta['base']}",
        f"==libname {meta['libname']}",
        "==bias 30",
        "==public",
    ]
    out.extend(f"==include {include}" for include in meta["includes"])

    for line in function_lines(conf):
        out.append(line)
        name = function_name(line)
        if name in varargs:
            out.append("==varargs")
            out.append(varargs[name])

    out.append("==end")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8")


def main(argv: list[str]) -> int:
    if len(argv) != 4 or argv[1] not in MODULES:
        modules = "|".join(sorted(MODULES))
        print(f"usage: {argv[0]} {modules} input.conf output.sfd", file=sys.stderr)
        return 2

    generate(argv[1], Path(argv[2]), Path(argv[3]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
