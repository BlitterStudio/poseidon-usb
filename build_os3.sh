#!/usr/bin/env sh
# SPDX-License-Identifier: APL-1.1
set -eu

IMAGE="${IMAGE:-sacredbanana/amiga-compiler:m68k-amigaos}"
HOST_OLD_POSEIDON_RELEASE="${OLD_POSEIDON_RELEASE:-}"

cd "$(dirname "$0")"

# Docker bind mounts require absolute paths.
if [ -n "$HOST_OLD_POSEIDON_RELEASE" ]; then
  case "$HOST_OLD_POSEIDON_RELEASE" in
    /*) ;;
    *)  HOST_OLD_POSEIDON_RELEASE="$PWD/$HOST_OLD_POSEIDON_RELEASE" ;;
  esac
fi

if [ "$#" -eq 0 ]; then
  set -- os3
fi

run_make='
  export PATH=/opt/m68k-amigaos/bin:$PATH
  make "$@"
  build_status=$?
  chown_status=0
  if [ -d build ]; then
    chown -R "$HOST_UID:$HOST_GID" build || chown_status=$?
  fi
  if [ "$build_status" -ne 0 ]; then
    exit "$build_status"
  fi
  exit "$chown_status"
'

# The sacredbanana image ships some NDK headers as root-only files, so the
# compiler runs as root and generated files are handed back to the host user.
if [ -n "$HOST_OLD_POSEIDON_RELEASE" ] && [ ! -e "$HOST_OLD_POSEIDON_RELEASE" ]; then
  echo "OLD_POSEIDON_RELEASE does not exist: $HOST_OLD_POSEIDON_RELEASE" >&2
  exit 2
fi

if [ -n "$HOST_OLD_POSEIDON_RELEASE" ]; then
  docker run --rm \
    -e HOME=/tmp \
    -e HOST_UID="$(id -u)" \
    -e HOST_GID="$(id -g)" \
    -e OLD_POSEIDON_RELEASE=/old-poseidon-release \
    -v "$PWD:/work" \
    -v "$HOST_OLD_POSEIDON_RELEASE:/old-poseidon-release:ro" \
    -w /work \
    "$IMAGE" \
    sh -lc "$run_make" sh "$@"
else
  docker run --rm \
    -e HOME=/tmp \
    -e HOST_UID="$(id -u)" \
    -e HOST_GID="$(id -g)" \
    -v "$PWD:/work" \
    -w /work \
    "$IMAGE" \
    sh -lc "$run_make" sh "$@"
fi
