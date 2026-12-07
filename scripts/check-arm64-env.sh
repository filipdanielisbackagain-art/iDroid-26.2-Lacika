#!/usr/bin/env bash
set -u

printf '%s\n' "iDroid-26.2-Lacika ARM64 environment check"
printf '%s\n' "=========================================="

OS="$(uname -s 2>/dev/null || echo unknown)"
ARCH="$(uname -m 2>/dev/null || echo unknown)"
printf 'Host OS: %s\nHost architecture: %s\n' "$OS" "$ARCH"

check_tool() {
    name="$1"
    if command -v "$name" >/dev/null 2>&1; then
        printf '[OK] %s: ' "$name"
        case "$name" in
            clang) clang --version 2>/dev/null | head -n 1 ;;
            git) git --version 2>/dev/null ;;
            make) make --version 2>/dev/null | head -n 1 ;;
            python3) python3 --version 2>/dev/null ;;
            cmake) cmake --version 2>/dev/null | head -n 1 ;;
            ninja) ninja --version 2>/dev/null ;;
            *) command -v "$name" ;;
        esac
    else
        printf '[MISSING] %s\n' "$name"
    fi
}

for tool in git clang make python3 cmake ninja; do
    check_tool "$tool"
done

case "$OS" in
    Darwin)
        printf '\nmacOS host detected. Checking Apple build tools...\n'
        check_tool xcodebuild
        check_tool xcrun
        if command -v xcrun >/dev/null 2>&1; then
            xcrun --sdk macosx --show-sdk-path 2>&1 || true
        fi
        if [ -d /Library/Developer/KDKs ]; then
            printf '[INFO] KDK directory exists: /Library/Developer/KDKs\n'
            ls -1 /Library/Developer/KDKs 2>/dev/null | head -n 10
        else
            printf '[INFO] No KDK directory found. Check the upstream requirements for your exact XNU revision and host.\n'
        fi
        ;;
    Linux)
        printf '\n[INFO] Linux host: useful for source analysis and project tooling.\n'
        printf '[WARN] The upstream XNU build instructions require Apple SDK/build dependencies; this check does not establish a supported Linux XNU build.\n'
        ;;
    *)
        printf '\n[INFO] Non-macOS host: use for source research unless upstream explicitly documents build support.\n'
        ;;
esac

if [ -n "${PREFIX:-}" ] && printf '%s' "$PREFIX" | grep -q 'com.termux'; then
    printf '\n[INFO] Termux environment detected. This is a source-research environment, not a documented XNU build host.\n'
fi

printf '\nNext: read docs/arm64-development-environment.md and docs/xnu-integration.md\n'
