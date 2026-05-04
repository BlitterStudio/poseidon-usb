#!/usr/bin/env python3
# SPDX-License-Identifier: APL-1.1
"""Generate the subset of AROS genmodule libdefs needed by OS3 probes."""

from __future__ import annotations

import datetime as _dt
import os as _os
import re
import sys
from pathlib import Path


def config_value(lines: list[str], key: str) -> str | None:
    in_config = False
    for raw in lines:
        stripped = raw.strip()
        if stripped == "##begin config":
            in_config = True
            continue
        if stripped == "##end config":
            break
        if not in_config or not stripped or stripped.startswith("#"):
            continue
        if stripped == key:
            return ""
        if stripped.startswith(key + " "):
            return stripped[len(key) + 1 :].strip()
    return None


def section_lines(lines: list[str], begin_marker: str, end_marker: str) -> list[str]:
    in_cdef = False
    out: list[str] = []
    for raw in lines:
        stripped = raw.strip()
        if stripped == begin_marker:
            in_cdef = True
            continue
        if stripped == end_marker:
            break
        if in_cdef:
            out.append(raw.rstrip())
    return out


def cdef_lines(lines: list[str]) -> list[str]:
    return section_lines(lines, "##begin cdef", "##end cdef")


def cdef_private_lines(lines: list[str]) -> list[str]:
    return section_lines(lines, "##begin cdefprivate", "##end cdefprivate")


def function_entries(lines: list[str]) -> list[str]:
    in_function_list = False
    out: list[str] = []
    for raw in lines:
        stripped = raw.strip()
        if stripped == "##begin functionlist":
            in_function_list = True
            continue
        if stripped == "##end functionlist":
            break
        if not in_function_list or not stripped or stripped.startswith("#"):
            continue
        out.append(stripped.rstrip(";"))
    return out


def parse_version(version: str) -> tuple[str, str]:
    match = re.fullmatch(r"(\d+)(?:\.(\d+))?", version)
    if not match:
        raise SystemExit(f"Unsupported version value: {version!r}")
    return match.group(1), match.group(2) or "0"


def guard_name(modname: str, suffix: str) -> str:
    raw = f"POSEIDON_OS3_{modname}_{suffix}_LIBDEFS_H"
    return re.sub(r"[^A-Za-z0-9_]", "_", raw).upper()


def function_name(line: str) -> str | None:
    match = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*\(", line)
    return match.group(1) if match else None


def source_function_declarations(source: Path) -> dict[str, str]:
    if not source.exists():
        return {}

    text = source.read_text(encoding="utf-8", errors="replace")
    out: dict[str, str] = {}
    for match in re.finditer(
        r"AROS_LH(?P<count>\d+)\s*\(\s*(?P<ret>[^,]+?)\s*,\s*"
        r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*,(?P<body>.*?)"
        r"LIBBASETYPEPTR\s*,",
        text,
        flags=re.S,
    ):
        return_type = " ".join(match.group("ret").split())
        name = match.group("name")
        if int(match.group("count")) == 0:
            args = "void"
        else:
            params: list[str] = []
            for arg in re.finditer(
                r"AROS_LHA\s*\(\s*([^,]+?)\s*,\s*"
                r"([A-Za-z_][A-Za-z0-9_]*)\s*,\s*([A-Za-z0-9_]+)\s*\)",
                match.group("body"),
                flags=re.S,
            ):
                arg_type = " ".join(arg.group(1).split())
                reg_name = arg.group(3).lower()
                params.append(f"register {arg_type} {arg.group(2)} __asm(\"{reg_name}\")")
            args = ", ".join(params)
        out[name] = f"extern {return_type} {name}({args});"
    return out


def function_return_type(line: str, name: str) -> str:
    match = re.match(rf"(.+?)\s+{re.escape(name)}\s*\(", line)
    if not match:
        raise SystemExit(f"Unsupported function list entry: {line!r}")
    return " ".join(match.group(1).split())


def function_table_lines(
    entries: list[str],
    declaration_overrides: dict[str, str] | None = None,
) -> tuple[list[str], list[str]]:
    declarations: list[str] = []
    table: list[str] = []
    declaration_overrides = declaration_overrides or {}

    for entry in entries:
        skip = re.fullmatch(r"\.skip\s+(\d+)", entry)
        if skip:
            table.extend(["    (APTR)OS3Class_Reserved,"] * int(skip.group(1)))
            continue

        name = function_name(entry)
        if not name:
            raise SystemExit(f"Unsupported function list entry: {entry!r}")
        declaration = declaration_overrides.get(name)
        if not declaration:
            return_type = function_return_type(entry, name)
            declaration = f"extern {return_type} {name}();"
        declarations.append(declaration)
        table.append(f"    (APTR){name},")

    return declarations, table


def generate(modname: str, suffix: str, conf: Path, output: Path) -> None:
    lines = conf.read_text(encoding="utf-8", errors="replace").splitlines()

    version = config_value(lines, "version") or "0.0"
    major, minor = parse_version(version)
    basename = config_value(lines, "basename") or modname
    libbase = config_value(lines, "libbase") or f"{modname}Base"
    libbasetype = config_value(lines, "libbasetype") or "struct Library"
    residentpri = config_value(lines, "residentpri") or "0"
    _epoch = _os.environ.get('SOURCE_DATE_EPOCH')
    _today = _dt.date.fromtimestamp(int(_epoch)) if _epoch else _dt.date.today()
    date = _today.strftime("%d.%m.%Y")
    module_filename = f"{modname}.{suffix}"
    guard = guard_name(modname, suffix)

    out: list[str] = [
        f"#ifndef {guard}",
        f"#define {guard}",
        "",
        "#include <exec/types.h>",
        "",
        f"#define GM_UNIQUENAME(n) {basename}_ ## n",
        f"#define LIBBASE          {libbase}",
        f"#define LIBBASETYPE      {libbasetype}",
        f"#define LIBBASETYPEPTR   {libbasetype} *",
        f"#define MOD_NAME_STRING  \"{module_filename}\"",
        f"#define MOD_DATE_STRING  \"{date}\"",
        f"#define MOD_VERS_STRING  \"{major}.{minor}\"",
        f"#define VERSION_NUMBER   {major}",
        f"#define MAJOR_VERSION    {major}",
        f"#define REVISION_NUMBER  {minor}",
        f"#define MINOR_VERSION    {minor}",
        f"#define VERSION_STRING   \"$VER: {module_filename} {major}.{minor} ({date})\\r\\n\"",
        "#define COPYRIGHT_STRING \"\"",
        "#define LIBEND           GM_UNIQUENAME(End)",
        "#define LIBFUNCTABLE     GM_UNIQUENAME(FuncTable)",
        f"#define RESIDENTPRI      {residentpri}",
        "#define RESIDENTFLAGS    0",
        "",
        "#include <aros/libcall.h>",
        "#include <aros/asmcall.h>",
        "#include <aros/symbolsets.h>",
    ]

    cdefs: list[str] = []
    if modname == "poseidon" and suffix == "library":
        out.append("")
        out.append("#include <sys/time.h>")
        out.append('#include "poseidon_intern.h"')
    else:
        cdefs = cdef_lines(lines)
        cdefs.extend(cdef_private_lines(lines))
    if cdefs:
        out.append("")
        out.extend(cdefs)

    declaration_overrides: dict[str, str] = {}
    if modname == "poseidon" and suffix == "library":
        declaration_overrides = source_function_declarations(conf.with_name(f"{modname}.{suffix}.c"))

    declarations, table = function_table_lines(function_entries(lines), declaration_overrides)
    if table:
        out.append("")
        if declarations:
            out.append("#define OS3_CLASS_USER_FUNCTION_DECLS \\")
            out.extend(f"{line} \\" for line in declarations[:-1])
            out.append(declarations[-1])
        out.append("")
        out.append("#define OS3_CLASS_USER_FUNCTIONS \\")
        out.extend(f"{line} \\" for line in table[:-1])
        out.append(table[-1])

    out.extend(["", f"#endif /* {guard} */"])
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(out) + "\n", encoding="utf-8")


def main(argv: list[str]) -> int:
    if len(argv) != 5:
        print(f"usage: {argv[0]} modname suffix input.conf output.h", file=sys.stderr)
        return 2

    generate(argv[1], argv[2], Path(argv[3]), Path(argv[4]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
