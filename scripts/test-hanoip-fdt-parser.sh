#!/usr/bin/env bash
set -euo pipefail
ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$(mktemp -d)"
trap 'rm -rf "$BUILD_DIR"' EXIT
clang -std=c11 -Wall -Wextra -Werror -pedantic \
 -I"$ROOT_DIR/devices/hanoip/include" \
 "$ROOT_DIR/devices/hanoip/device_tree_fdt.c" \
 "$ROOT_DIR/devices/hanoip/device_tree_fdt_parser.c" \
 "$ROOT_DIR/tests/hanoip_fdt_parser_test.c" \
 -o "$BUILD_DIR/hanoip_fdt_parser_test"
"$BUILD_DIR/hanoip_fdt_parser_test"
