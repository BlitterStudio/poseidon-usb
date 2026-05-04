#!/usr/bin/env python3
# SPDX-License-Identifier: APL-1.1
"""Compare the generated OS3 package with the old Poseidon V4 release layout."""

from __future__ import annotations

import argparse
import fnmatch
import json
import os
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path


REPO_ROOT = Path(__file__).resolve().parents[1]
DEFAULT_POLICY = REPO_ROOT / "tools" / "os3_release_inventory_policy.json"
DEFAULT_NEW_PACKAGE = REPO_ROOT / "build" / "os3" / "package" / "Poseidon"
HOST_JUNK_NAMES = {".DS_Store"}


@dataclass(frozen=True)
class Rule:
    match: str
    pattern: str
    reason: str

    def matches(self, path: str) -> bool:
        if self.match == "path":
            return path == self.pattern
        if self.match == "prefix":
            return path.startswith(self.pattern)
        if self.match == "glob":
            return fnmatch.fnmatch(path, self.pattern)
        raise ValueError(f"unsupported policy match type: {self.match}")


def fail(message: str) -> None:
    raise SystemExit(f"error: {message}")


def is_host_junk(path: Path) -> bool:
    return any(part in HOST_JUNK_NAMES or part.startswith("._") for part in path.parts)


def tree_inventory(root: Path) -> set[str]:
    if not root.is_dir():
        fail(f"not a directory: {root}")
    result: set[str] = set()
    for path in root.rglob("*"):
        if path.is_file():
            rel = path.relative_to(root)
            if not is_host_junk(rel):
                result.add(rel.as_posix())
    return result


def lha_inventory(archive: Path, lha: str) -> set[str]:
    if not archive.is_file():
        fail(f"not a file: {archive}")
    proc = subprocess.run(
        [lha, "l", str(archive)],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        check=False,
    )
    if proc.returncode:
        fail(f"{lha} could not list {archive}:\n{proc.stderr.strip() or proc.stdout.strip()}")

    paths: list[str] = []
    for line in proc.stdout.splitlines():
        if not line or line.startswith(("PERMISSION", "----------")):
            continue
        parts = line.split(None, 7)
        if len(parts) != 8:
            continue
        perm = parts[0]
        if perm.startswith("d"):
            continue
        paths.append(parts[7].rstrip("/"))

    if not paths:
        fail(f"no files found in archive listing: {archive}")

    first_parts = [path.split("/", 1)[0] for path in paths if "/" in path]
    if first_parts and len(first_parts) == len(paths) and len(set(first_parts)) == 1:
        root_prefix = first_parts[0] + "/"
        paths = [path[len(root_prefix) :] for path in paths]

    return {
        path
        for path in paths
        if path and not is_host_junk(Path(path))
    }


def load_inventory(path: Path, lha: str) -> set[str]:
    if path.is_dir():
        return tree_inventory(path)
    return lha_inventory(path, lha)


def load_policy(path: Path) -> tuple[list[Rule], list[Rule]]:
    data = json.loads(path.read_text(encoding="utf-8"))
    old_only = [Rule(**item) for item in data.get("old_only", [])]
    new_only = [Rule(**item) for item in data.get("new_only", [])]
    return old_only, new_only


def classify(paths: set[str], rules: list[Rule]) -> tuple[dict[str, str], list[str]]:
    accepted: dict[str, str] = {}
    unexpected: list[str] = []
    for path in sorted(paths):
        rule = next((candidate for candidate in rules if candidate.matches(path)), None)
        if rule:
            accepted[path] = rule.reason
        else:
            unexpected.append(path)
    return accepted, unexpected


def print_paths(title: str, paths: list[str], *, limit: int) -> None:
    print(title)
    if not paths:
        print("  none")
        return
    for path in paths[:limit]:
        print(f"  {path}")
    if len(paths) > limit:
        print(f"  ... {len(paths) - limit} more")


def print_accepted(title: str, paths: dict[str, str], *, limit: int) -> None:
    print(title)
    if not paths:
        print("  none")
        return
    for idx, (path, reason) in enumerate(paths.items()):
        if idx >= limit:
            print(f"  ... {len(paths) - limit} more")
            break
        print(f"  {path} ({reason})")


def compare(args: argparse.Namespace) -> int:
    old_path = args.old
    if old_path is None:
        env_old = os.environ.get("OLD_POSEIDON_RELEASE")
        if env_old:
            old_path = Path(env_old)
    if old_path is None:
        fail("pass --old /path/to/PoseidonV4 or set OLD_POSEIDON_RELEASE")

    old = load_inventory(old_path, args.lha)
    new = load_inventory(args.new, args.lha)
    old_rules, new_rules = load_policy(args.policy)

    old_only = old - new
    new_only = new - old
    accepted_old, unexpected_old = classify(old_only, old_rules)
    accepted_new, unexpected_new = classify(new_only, new_rules)

    print(f"Old release files: {len(old)}")
    print(f"New package files:  {len(new)}")
    print(f"Common files:       {len(old & new)}")
    print()
    print_accepted("Accepted old-only gaps:", accepted_old, limit=args.limit)
    print()
    print_paths("Unexpected old-only gaps:", unexpected_old, limit=args.limit)
    print()
    print_accepted("Accepted new-only additions:", accepted_new, limit=args.limit)
    print()
    print_paths("Unexpected new-only additions:", unexpected_new, limit=args.limit)

    if unexpected_old or unexpected_new:
        return 1
    return 0


def inventory(args: argparse.Namespace) -> int:
    for path in sorted(load_inventory(args.path, args.lha)):
        print(path)
    return 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    subparsers = parser.add_subparsers(dest="command", required=True)

    inv = subparsers.add_parser("inventory", help="print normalized file inventory")
    inv.add_argument("path", type=Path)
    inv.add_argument("--lha", default="lha")
    inv.set_defaults(func=inventory)

    cmp_parser = subparsers.add_parser("compare", help="compare old and new package inventories")
    cmp_parser.add_argument("--old", type=Path)
    cmp_parser.add_argument("--new", type=Path, default=DEFAULT_NEW_PACKAGE)
    cmp_parser.add_argument("--policy", type=Path, default=DEFAULT_POLICY)
    cmp_parser.add_argument("--lha", default="lha")
    cmp_parser.add_argument("--limit", type=int, default=80)
    cmp_parser.set_defaults(func=compare)

    args = parser.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
