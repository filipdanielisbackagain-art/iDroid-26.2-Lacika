#!/data/data/com.termux/files/usr/bin/bash
set -euo pipefail

if ! command -v pkg >/dev/null 2>&1; then
    echo "This script must be run inside Termux." >&2
    exit 1
fi

echo "Installing source-research tools for iDroid-26.2-Lacika..."
pkg update
pkg install -y git clang make cmake ninja python perl pkg-config openssl zlib ccache

echo
echo "Termux research toolchain installed."
echo "This does not install Apple's macOS SDK or KDK and does not make Termux a supported XNU build host."
echo "Run: bash scripts/check-arm64-env.sh"
