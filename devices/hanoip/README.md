# Motorola Moto G60 (hanoip)

This directory contains device-specific research and independently authored
platform groundwork for the Motorola Moto G60.

## Initial target profile

- Device codename: hanoip
- Device-tree SoC identity: Qualcomm SDMMAGPIE (`qcom,sdmmagpie`)
- Reported platform family: Qualcomm SM7150 / Snapdragon 732G
- CPU architecture: ARM64
- GPU family: Adreno 618
- Firmware baseline examined: Android 12, build S2RIS32.32-20-9-9-2-3

Keep the device-tree compatible string as observed. The marketing/platform
identifiers should be reconciled against authoritative platform documentation.

## Source code

- `platform.c` exposes a static platform descriptor; it does not initialize
  hardware.
- `device_tree_fdt.c` validates the standard FDT header.
- `device_tree_fdt_parser.c` walks the FDT reservation map and structure
  tokens without allocation. It exposes callbacks for nodes, properties and
  memory reservations.
- Public interfaces are in `include/hanoip/`.

## Parser contract and limitations

- The caller must provide a valid readable buffer and its actual accessible
  length. Never cast an unchecked physical address into a C pointer.
- Callback strings and property values point into the caller's DTB buffer;
  they must not be retained after that buffer is released or modified.
- Maximum nesting depth is fixed at `HANOIP_FDT_MAX_DEPTH`.
- The parser validates the standard block order and token structure. It does
  not interpret Qualcomm property semantics or initialize hardware.
- It does not convert the FDT into Apple's XNU SecureDT representation.

This is host-testable research code, not a boot implementation. No XNU kernel
has been built or booted on the Moto G60.

## Host tests

Run:

```sh
make test-hanoip-fdt
make test-hanoip-fdt-parser
```

The parser tests use a small synthetic DTB fixture. They do not replace tests
against the extracted Motorola firmware DTB.

## Next engineering steps

1. Expand malformed-input tests and run the parser against the local
   hanoip-main.dtb without publishing proprietary firmware data.
2. Research the exact Apple XNU SecureDT representation and boot handoff.
3. Design a separate, testable FDT-to-SecureDT conversion layer only after
   the required Apple format and properties are understood.
4. Continue platform-specific boot research after the format boundary is clear.
