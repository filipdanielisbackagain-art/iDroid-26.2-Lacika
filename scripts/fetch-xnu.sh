#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
DEST="$ROOT/third_party/xnu"
UPSTREAM="https://github.com/apple-oss-distributions/xnu.git"
REF="${1:-main}"

if ! command -v git >/dev/null 2>&1; then
    echo "git is required. Install it and retry." >&2
    exit 1
fi

mkdir -p "$ROOT/third_party"

if [ -e "$DEST" ]; then
    if [ ! -d "$DEST/.git" ]; then
        echo "Refusing to overwrite $DEST because it exists and is not a Git checkout." >&2
        exit 1
    fi
    echo "Updating existing XNU checkout..."
    git -C "$DEST" fetch --filter=blob:none origin "$REF"
    git -C "$DEST" checkout --detach FETCH_HEAD
else
    echo "Cloning Apple's public XNU source (ref: $REF)..."
    git clone --filter=blob:none --single-branch --branch "$REF" "$UPSTREAM" "$DEST"
    git -C "$DEST" checkout --detach
fi

REV="$(git -C "$DEST" rev-parse HEAD)"
echo
echo "XNU source checkout ready:"
echo "  Path: $DEST"
echo "  Commit: $REV"
echo
echo "Record this full commit SHA in your experiment notes."
echo "The upstream source is kept outside the project-authored source tree."
