# Upstream AROS Sync Workflow

This repo is a relocated extraction from AROS:

- AROS `rom/usb/` maps to local `src/`.
- Selected AROS `compiler/include/...` headers map to local `include/`.
- The AROS Gorilla Trident icon source maps to local `support/icons/trident/`.
- AROS top-level `LICENSE` and `ACKNOWLEDGEMENTS` are kept at the local root.
- `README.md`, `CREDITS.md`, and the docs under `docs/` are local standalone
  repository documentation and are not imported from AROS.

Because the paths are relocated, plain `git cherry-pick` cannot be used
directly. Use `tools/aros_sync.py` to generate relocated patches from AROS
commits or ranges.

The current upstream baseline is tracked in `upstream/aros.json`.

One imported path has separate upstream provenance: AROS tracks
`rom/usb/trident/catalogs` as a git submodule from
`https://github.com/aros-translation-team/trident.git`. This repo vendors those
catalog sources under `src/trident/catalogs/` so Trident can build standalone.
The currently imported catalog commit is recorded in `upstream/aros.json`.

## Check For Updates

With an AROS checkout next to this repo:

```sh
tools/aros_sync.py status --aros-dir ../AROS --fetch --to origin/master
```

This prints the AROS commits and diffstat touching the imported paths since the
last recorded import commit.

For a more actionable standalone-porting report:

```sh
tools/aros_sync.py report --aros-dir ../AROS --to origin/master
```

This adds mapped local paths, likely affected OS3 build areas, and the local
checks to run after applying the update.

## Preview The Relocated Patch

```sh
tools/aros_sync.py patch --aros-dir ../AROS --to origin/master > /tmp/aros-poseidon.patch
less /tmp/aros-poseidon.patch
```

Check whether it applies cleanly:

```sh
tools/aros_sync.py check --aros-dir ../AROS --to origin/master
```

## Apply A Linear Upstream Sync

Use this when you want all imported-path changes from the recorded baseline to
the selected AROS target revision:

```sh
tools/aros_sync.py apply --aros-dir ../AROS --to origin/master
git diff
./build_os3.sh os3-check
OLD_POSEIDON_RELEASE=/path/to/PoseidonV4 ./build_os3.sh os3-release-compare
```

If the patch applies, the script updates `upstream/aros.json` to the resolved
AROS target commit. Review the result and commit it with a message that records
the AROS range.

By default, `apply` refuses to run if this repo has staged, unstaged, or
untracked worktree changes. Ignored generated files such as `build/` do not
block it. Commit or stash local work first, or pass `--allow-dirty` when you
intentionally want to apply onto a dirty worktree.

## Cherry-Pick One AROS Commit

Use this when one upstream AROS commit is useful but you do not want to advance
the whole import baseline yet:

```sh
tools/aros_sync.py status --aros-dir ../AROS --from <commit>^ --to <commit>
tools/aros_sync.py check --aros-dir ../AROS --from <commit>^ --to <commit>
tools/aros_sync.py apply --aros-dir ../AROS --from <commit>^ --to <commit> --no-metadata
git diff
./build_os3.sh os3-check
```

Commit the result manually and include the source AROS commit hash in the
message. Keep `--no-metadata` for this case, because the baseline has not moved
linearly.

## Conflicts

`tools/aros_sync.py apply` uses `git apply --reject`. If a local standalone
change conflicts with an AROS update, Git leaves `.rej` files next to the
affected files. Resolve those manually, delete the `.rej` files, then rerun the
OS3 build.

## Imported Path Set

The script tracks:

- `rom/usb/`
- `compiler/include/libraries/poseidon.h`
- `compiler/include/libraries/usbclass.h`
- `compiler/include/devices/usb*.h`
- `compiler/include/devices/usbhardware.h`
- `compiler/include/hardware/usb/`
- `images/IconSets/Gorilla/Icons/Medium/AROS/Prefs/Trident.info.src`
- `images/IconSets/Gorilla/Icons/Medium/AROS/Prefs/Trident.png`
- `LICENSE`
- `ACKNOWLEDGEMENTS`

If AROS adds new public Poseidon/USB headers outside this set, update both
`tools/aros_sync.py` and `upstream/aros.json`.

For Trident catalog updates, check the AROS submodule gitlink at
`rom/usb/trident/catalogs`, fetch the translation repo, then copy the matching
catalog source files into `src/trident/catalogs/` and update the catalog
submodule commit recorded in `upstream/aros.json`.
