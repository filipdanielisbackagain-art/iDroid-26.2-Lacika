#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CC="${CC:-clang}"
BUILD_DIR="$(mktemp -d)"
trap 'rm -rf "$BUILD_DIR"' EXIT

"$CC" \
    -std=c11 \
    -Wall -Wextra -Werror -pedantic \
    -I"$ROOT_DIR/devices/hanoip/include" \
    "$ROOT_DIR/devices/hanoip/device_tree_fdt.c" \
    "$ROOT_DIR/tests/hanoip_fdt_header_test.c" \
    -o "$BUILD_DIR/hanoip_fdt_header_test"

"$BUILD_DIR/hanoip_fdt_header_test"
