#!/usr/bin/env python3
# SPDX-License-Identifier: APL-1.1
"""Preview and apply relocated updates from the upstream AROS repository."""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path


REPO_ROOT = Path(__file__).resolve().parents[1]
DEFAULT_METADATA = REPO_ROOT / "upstream" / "aros.json"

_GLOB_CHARS = frozenset("*?[")


def _is_glob(pattern: str) -> bool:
    return any(ch in _GLOB_CHARS for ch in pattern)


def load_path_config(metadata: dict) -> tuple[list[str], list[tuple[str, str]]]:
    """Derive git pathspecs and path mappings from ``metadata``.

    ``metadata["path_mappings"]`` entries with an ``upstream`` field containing
    glob characters (``*``, ``?``, ``[``) are translated to ``:(glob)`` git
    pathspecs and their enclosing directory is used as the mapping prefix.
    Directory entries (``upstream`` ending with ``/``) map as prefixes; the
    pathspec drops the trailing slash to match the original behaviour.
    """
    upstream_paths: list[str] = []
    mappings: list[tuple[str, str]] = []
    seen_paths: set[str] = set()
    seen_mappings: set[tuple[str, str]] = set()

    for entry in metadata.get("path_mappings", []):
        upstream = entry["upstream"]
        local = entry["local"]

        if _is_glob(upstream):
            pathspec = f":(glob){upstream}"
            parent, sep, _ = upstream.rpartition("/")
            if not sep:
                raise SystemExit(
                    f"Glob path_mapping {upstream!r} must contain a directory prefix."
                )
            mapping_upstream = parent + "/"
            mapping_local = local if local.endswith("/") else local + "/"
        elif upstream.endswith("/"):
            pathspec = upstream.rstrip("/")
            mapping_upstream = upstream
            mapping_local = local
        else:
            pathspec = upstream
            mapping_upstream = upstream
            mapping_local = local

        if pathspec not in seen_paths:
            seen_paths.add(pathspec)
            upstream_paths.append(pathspec)

        key = (mapping_upstream, mapping_local)
        if key not in seen_mappings:
            seen_mappings.add(key)
            mappings.append(key)

    return upstream_paths, mappings


UPSTREAM_PATHS, PATH_MAPPINGS = load_path_config(
    json.loads(DEFAULT_METADATA.read_text(encoding="utf-8"))
)


def run(
    args: list[str],
    cwd: Path,
    *,
    check: bool = True,
    input_bytes: bytes | None = None,
) -> subprocess.CompletedProcess[bytes]:
    return subprocess.run(
        args,
        cwd=cwd,
        input=input_bytes,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=check,
    )


def git(args: list[str], cwd: Path, *, input_bytes: bytes | None = None) -> bytes:
    try:
        return run(["git", *args], cwd, input_bytes=input_bytes).stdout
    except subprocess.CalledProcessError as exc:
        sys.stderr.write(exc.stderr.decode("utf-8", errors="replace"))
        raise SystemExit(exc.returncode) from exc


def load_metadata(path: Path) -> dict:
    return json.loads(path.read_text(encoding="utf-8"))


def write_metadata(path: Path, metadata: dict, imported_commit: str) -> None:
    metadata["imported_commit"] = imported_commit
    path.write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")


def resolve_ref(aros_dir: Path, ref: str) -> str:
    return git(["rev-parse", ref], aros_dir).decode().strip()


def ensure_aros_repo(aros_dir: Path) -> None:
    if not (aros_dir / ".git").exists():
        raise SystemExit(
            f"AROS checkout not found at {aros_dir}. "
            "Use --aros-dir or clone https://github.com/aros-development-team/AROS.git."
        )


def maybe_fetch(aros_dir: Path, enabled: bool) -> None:
    if enabled:
        sys.stderr.write("Fetching AROS origin...\n")
        git(["fetch", "--prune", "origin"], aros_dir)


def ensure_worktree_clean() -> None:
    status = git(
        ["status", "--porcelain=v1", "--untracked-files=normal", "--ignored=no", "--"],
        REPO_ROOT,
    ).decode("utf-8", errors="replace")
    if not status:
        return

    preview_lines = status.splitlines()[:12]
    preview = "\n".join(f"  {line}" for line in preview_lines)
    if len(status.splitlines()) > len(preview_lines):
        preview += "\n  ..."

    raise SystemExit(
        "Refusing to apply upstream sync with local worktree changes:\n"
        f"{preview}\n"
        "Commit or stash them first, or pass --allow-dirty."
    )


def map_path(path: str) -> str | None:
    for upstream, local in PATH_MAPPINGS:
        if upstream.endswith("/") and path.startswith(upstream):
            return local + path[len(upstream) :]
        if path == upstream:
            return local
    return None


def map_ab_path(path: str) -> str:
    if path == "/dev/null":
        return path

    prefix = ""
    raw = path
    if path.startswith(("a/", "b/")):
        prefix = path[:2]
        raw = path[2:]

    mapped = map_path(raw)
    if mapped is None:
        raise SystemExit(f"Patch contains an unmapped upstream path: {raw}")
    return prefix + mapped


def transform_patch_line(line: str) -> str:
    if line.startswith("diff --git "):
        parts = line.rstrip("\n").split(" ")
        if len(parts) != 4:
            raise SystemExit(f"Unsupported diff header: {line.rstrip()}")
        return f"diff --git {map_ab_path(parts[2])} {map_ab_path(parts[3])}\n"

    if line.startswith(("--- ", "+++ ")):
        marker = line[:4]
        path, sep, rest = line[4:].rstrip("\n").partition("\t")
        mapped = map_ab_path(path)
        return marker + mapped + (sep + rest if sep else "") + "\n"

    for prefix in ("rename from ", "rename to ", "copy from ", "copy to "):
        if line.startswith(prefix):
            path = line[len(prefix) :].rstrip("\n")
            mapped = map_path(path)
            if mapped is None:
                raise SystemExit(f"Patch contains an unmapped upstream path: {path}")
            return prefix + mapped + "\n"

    match = re.match(r"Binary files (a/[^ ]+) and (b/[^ ]+) differ\n", line)
    if match:
        return f"Binary files {map_ab_path(match.group(1))} and {map_ab_path(match.group(2))} differ\n"

    return line


def relocated_patch(aros_dir: Path, start: str, end: str) -> bytes:
    patch = git(
        [
            "diff",
            "--binary",
            "--find-renames",
            start,
            end,
            "--",
            *UPSTREAM_PATHS,
        ],
        aros_dir,
    )
    text = patch.decode("utf-8", errors="surrogateescape")
    transformed = "".join(transform_patch_line(line) for line in text.splitlines(True))
    return transformed.encode("utf-8", errors="surrogateescape")


def print_status(aros_dir: Path, start: str, end: str) -> None:
    commits = git(
        ["log", "--oneline", f"{start}..{end}", "--", *UPSTREAM_PATHS],
        aros_dir,
    ).decode("utf-8", errors="replace").strip()
    stat = git(
        ["diff", "--stat", start, end, "--", *UPSTREAM_PATHS],
        aros_dir,
    ).decode("utf-8", errors="replace").strip()

    print(f"AROS range: {start}..{end}")
    print()
    print("Commits touching imported paths:")
    print(commits or "  none")
    print()
    print("Diffstat:")
    print(stat or "  none")


def diff_name_status(aros_dir: Path, start: str, end: str) -> list[tuple[str, list[str]]]:
    output = git(
        ["diff", "--name-status", "--find-renames", start, end, "--", *UPSTREAM_PATHS],
        aros_dir,
    ).decode("utf-8", errors="replace")
    result: list[tuple[str, list[str]]] = []
    for line in output.splitlines():
        fields = line.split("\t")
        if len(fields) >= 2:
            result.append((fields[0], fields[1:]))
    return result


def classify_touchpoint(path: str) -> str:
    if path.startswith("include/"):
        return "SDK headers and any code including the public USB/Poseidon headers"
    if path.startswith("support/icons/"):
        return "Workbench icon generation"
    if path.startswith("src/trident/catalogs/"):
        return "Trident catalogs and locale generation"
    if path.startswith("src/trident/"):
        return "Trident preferences GUI"
    if path.startswith("src/poseidon/shellcommands/"):
        return "Poseidon shell tools"
    if path.startswith("src/poseidon/"):
        return "poseidon.library"
    if path.startswith("src/classes/"):
        parts = path.split("/")
        if len(parts) > 2:
            return f"{parts[2]} USB class"
        return "USB class build"
    if path.startswith(("src/pciusb/", "src/pcixhci/", "src/vusbhc/")):
        return "AROS controller code, currently imported but not OS3-packaged"
    if path in {"LICENSE", "ACKNOWLEDGEMENTS"}:
        return "repository provenance/legal files"
    return "imported source"


def print_report(aros_dir: Path, start: str, end: str) -> None:
    print_status(aros_dir, start, end)
    records = diff_name_status(aros_dir, start, end)

    print()
    print("Mapped file changes:")
    if not records:
        print("  none")
    touchpoints: set[str] = set()
    for status, paths in records:
        mapped_paths: list[str] = []
        for path in paths:
            mapped = map_path(path)
            if mapped is None:
                mapped = f"(unmapped) {path}"
            else:
                touchpoints.add(classify_touchpoint(mapped))
            mapped_paths.append(mapped)

        if len(mapped_paths) == 2 and status.startswith(("R", "C")):
            print(f"  {status} {mapped_paths[0]} -> {mapped_paths[1]}")
        else:
            print(f"  {status} " + " ".join(mapped_paths))

    print()
    print("Likely standalone touchpoints:")
    if touchpoints:
        for item in sorted(touchpoints):
            print(f"  - {item}")
    else:
        print("  none")

    print()
    print("Suggested local checks after applying:")
    print("  ./build_os3.sh os3-check")
    print("  OLD_POSEIDON_RELEASE=/path/to/PoseidonV4 ./build_os3.sh os3-release-compare")


def apply_patch(patch: bytes) -> None:
    if not patch:
        sys.stderr.write("No mapped upstream changes to apply.\n")
        return

    proc = run(
        ["git", "apply", "--reject", "--whitespace=nowarn", "-"],
        REPO_ROOT,
        check=False,
        input_bytes=patch,
    )
    if proc.stdout:
        sys.stdout.buffer.write(proc.stdout)
    if proc.stderr:
        sys.stderr.buffer.write(proc.stderr)
    if proc.returncode:
        raise SystemExit(proc.returncode)


def check_patch(patch: bytes) -> None:
    if not patch:
        print("No mapped upstream changes to apply.")
        return

    proc = run(
        ["git", "apply", "--check", "--whitespace=nowarn", "-"],
        REPO_ROOT,
        check=False,
        input_bytes=patch,
    )
    if proc.stdout:
        sys.stdout.buffer.write(proc.stdout)
    if proc.stderr:
        sys.stderr.buffer.write(proc.stderr)
    if proc.returncode:
        raise SystemExit(proc.returncode)
    print("Relocated patch applies cleanly.")


def common_args(parser: argparse.ArgumentParser) -> None:
    parser.add_argument(
        "--metadata",
        type=Path,
        default=DEFAULT_METADATA,
        help="metadata file containing the imported AROS commit",
    )
    parser.add_argument(
        "--aros-dir",
        type=Path,
        default=REPO_ROOT.parent / "AROS",
        help="local checkout of https://github.com/aros-development-team/AROS",
    )
    parser.add_argument(
        "--from",
        dest="start",
        help="upstream base revision; defaults to upstream/aros.json imported_commit",
    )
    parser.add_argument(
        "--to",
        dest="end",
        default="origin/master",
        help="upstream target revision",
    )
    parser.add_argument(
        "--fetch",
        action="store_true",
        help="fetch AROS origin before resolving revisions",
    )


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    subparsers = parser.add_subparsers(dest="command", required=True)

    for name in ("status", "report", "patch", "check", "apply"):
        sub = subparsers.add_parser(name)
        common_args(sub)
        if name == "apply":
            sub.add_argument(
                "--no-metadata",
                action="store_true",
                help="do not update upstream/aros.json after a successful apply",
            )
            sub.add_argument(
                "--allow-dirty",
                action="store_true",
                help="allow applying with local worktree changes in this repo",
            )

    args = parser.parse_args(argv)
    metadata = load_metadata(args.metadata)
    if args.metadata.resolve() != DEFAULT_METADATA.resolve():
        global UPSTREAM_PATHS, PATH_MAPPINGS
        UPSTREAM_PATHS, PATH_MAPPINGS = load_path_config(metadata)
    aros_dir = args.aros_dir.resolve()
    ensure_aros_repo(aros_dir)
    maybe_fetch(aros_dir, args.fetch)

    start = resolve_ref(aros_dir, args.start or metadata["imported_commit"])
    end = resolve_ref(aros_dir, args.end)

    if args.command == "status":
        print_status(aros_dir, start, end)
        return 0

    if args.command == "report":
        print_report(aros_dir, start, end)
        return 0

    patch = relocated_patch(aros_dir, start, end)

    if args.command == "patch":
        sys.stdout.buffer.write(patch)
        return 0

    if args.command == "check":
        check_patch(patch)
        return 0

    if args.command == "apply":
        if not args.allow_dirty:
            ensure_worktree_clean()
        apply_patch(patch)
        if not args.no_metadata:
            write_metadata(args.metadata, metadata, end)
            print(f"Updated {args.metadata} imported_commit to {end}.")
        return 0

    raise AssertionError(args.command)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
