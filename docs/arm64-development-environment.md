# ARM64 development environment

## Purpose

This guide establishes a repeatable environment for source inspection, cross-platform research, and (where supported) upstream XNU build experiments. ARM64 is the CPU architecture family; it does not by itself provide support for the Moto G60 board.

## Important host distinction

### Android / Termux on the Moto G60

Termux is useful for:
- Cloning and browsing source repositories.
- Running Git, Python, shell scripts, and host-side analysis tools.
- Recording device properties and collecting non-sensitive diagnostic output.
- Reviewing build files and preparing patches.

Termux on Android is **not an officially documented XNU build host**. Installing Clang and Make does not provide Apple's macOS SDK, Kernel Debug Kit (KDK), or the complete Apple build environment. Do not expect the upstream XNU build to work natively in Termux.

### macOS build host

Apple's external-developer XNU instructions describe an Xcode toolchain, an SDK matching the intended macOS build environment, and additional dependencies. Apple silicon builds may also require the matching Kernel Debug Kit. Follow the prerequisites in the upstream XNU README for the exact revision being built.

Useful checks on macOS:

```sh
uname -m
xcode-select -p
xcodebuild -version
xcrun --sdk macosx --show-sdk-path
clang --version
make --version
```

Do not substitute an arbitrary SDK or KDK version. Record the macOS version, Xcode version, SDK path, KDK version, and XNU revision in every build report.

## Termux research setup

From Termux, run:

```sh
pkg update
pkg upgrade
pkg install git clang make cmake ninja python perl pkg-config openssl zlib ccache
```

Then check the environment:

```sh
bash scripts/check-arm64-env.sh
```

This prepares a source-research workstation. It does not create an Apple SDK or make Termux a supported XNU kernel build host.

## Reproducibility

For each experiment, record:

- Host operating system and version.
- CPU architecture from `uname -m`.
- Compiler and linker versions.
- Git revision of this project.
- Exact XNU upstream commit.
- SDK and KDK versions, when applicable.
- Full command line and exit status.
- Relevant logs with personal identifiers removed.

## Safety

Do not flash experimental kernels or boot components to the daily-use phone. First establish a controlled emulator or supported development-host workflow and a verified device recovery procedure.
