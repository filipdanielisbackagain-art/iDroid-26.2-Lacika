# Motorola Moto G60 (hanoip)

This directory contains device-specific research and the first independently
authored platform code for the Motorola Moto G60.

## Initial target profile

- Device codename: hanoip
- SoC platform: Qualcomm SM7150
- Commercial SoC: Snapdragon 732G
- CPU architecture: ARM64
- GPU family: Adreno 618
- Previously reported Android baseline: Android 12

These details are initial project context and must be checked against the exact
hardware variant and firmware under test.

## Initial source code

- `platform.c` exposes a static platform descriptor. It does not probe or
  initialize hardware.
- `device_tree_fdt.c` safely validates a standard FDT/DTB version-17 header
  against a caller-supplied accessible buffer length. It does not parse nodes.
- Public interfaces are in `include/hanoip/`.

## Current limitations

This is host-testable groundwork, not a boot implementation:

- No hardware is probed or initialized.
- The FDT parser currently validates only the header, not nodes or properties.
- No converter to Apple's XNU SecureDT representation exists yet.
- Interrupt controller, timer, memory map, display and storage are unknown.
- No XNU kernel has been built or booted on the Moto G60.

The FDT buffer and its accessible length must come from a trusted boot
handoff. Never pass an unchecked physical address as a C pointer.

## Next engineering steps

1. Add unit tests for the FDT header validator.
2. Parse FDT structure tokens with strict bounds checking.
3. Identify the actual DTB and boot handoff used by the target firmware.
4. Design and test a separate converter for the exact XNU SecureDT format.
5. Only then begin platform-specific initialization work.
