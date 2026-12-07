# Hanoip Device-Tree Research

## Scope and provenance

This note records observations from the stock Motorola firmware for the
Motorola Moto G60 (XT2135-2), build
`S2RIS32.32-20-9-9-2-3`. The user extracted the vendor boot image and DTBO
image locally and decoded the main device tree with `dtc`.

The original DTB and decompiled DTS are research inputs kept outside this
repository. Do not commit proprietary firmware images, extracted DTBs, or
decompiled vendor DTS files unless their redistribution terms have been
checked and permission is clear.

These observations describe the firmware device tree. They do not establish
that XNU supports this board or that any component is ready for XNU.

## Confirmed observations

| Item | Device-tree evidence | Status |
|---|---|---|
| Root platform identity | `model = "Qualcomm Technologies, Inc. SDMMAGPIE SoC"` and `compatible = "qcom,sdmmagpie"` | Confirmed |
| CPU nodes | Eight nodes with `device_type = "cpu"` | Confirmed |\n| CPU topology capacity | CPU0–CPU5 report `capacity-dmips-mhz = <0x400>`; CPU6–CPU7 report `<0x6cc>` | Confirmed capacity values; cluster interpretation is an inference |
| CPU ISA declaration | CPU nodes use `compatible = "arm,armv8"` | Confirmed |
| CPU startup method | CPU nodes specify `enable-method = "psci"` | Confirmed |
| PSCI firmware interface | `compatible = "arm,psci-1.0"`, `method = "smc"` | Confirmed declaration |
| Interrupt controller | A node declares `compatible = "arm,gic-v3"` | Confirmed |
| Qualcomm PDC interrupt controller | A node declares `compatible = "qcom,pdc-sdmmagpie"` | Confirmed |
| Generic timer | `compatible = "arm,armv8-timer"` | Confirmed |
| Timer clock-frequency property | `0x0124f800` = 19,200,000 Hz | Confirmed |
| Kernel command line in `/chosen` | `rcupdate.rcu_expedited=1 rcu_nocbs=0-7` | Confirmed |

The device-tree root's `qcom,sdmmagpie` identity should be preserved as
reported. Do not silently substitute a Snapdragon marketing name or infer a
different Qualcomm platform ID without corroborating Motorola/Qualcomm
documentation.

## CPU topology observations

The eight CPU nodes use the following MPIDR-style `reg` values and capacity
properties in the main tree:

| CPU node | `reg` value | `capacity-dmips-mhz` |
|---|---:|---:|
| CPU0 | `0x000` | `0x400` (1024) |
| CPU1 | `0x100` | `0x400` (1024) |
| CPU2 | `0x200` | `0x400` (1024) |
| CPU3 | `0x300` | `0x400` (1024) |
| CPU4 | `0x400` | `0x400` (1024) |
| CPU5 | `0x500` | `0x400` (1024) |
| CPU6 | `0x600` | `0x6cc` (1740) |
| CPU7 | `0x700` | `0x6cc` (1740) |

All eight nodes specify `enable-method = "psci"`. The different capacity
values indicate two performance-capacity groups: six lower-capacity CPUs and
two higher-capacity CPUs. This is consistent with a heterogeneous 6+2 CPU
configuration, but these properties alone do not prove the exact Cortex core
models or their clock frequencies. Confirm those separately from compatible
CPU implementation data and clock/operating-point descriptions.

## Memory-node caveat and reserved memory

The decompiled main tree contains a `memory` node whose `reg` property is
`<0x00 0x00 0x00 0x00>`. This is not a valid usable RAM range and must not be
interpreted as the phone having no RAM. The memory description may be
populated or modified by the boot chain, supplied through another firmware
mechanism, or represented in a different tree/overlay. The effective physical
memory map remains **unknown** until the boot-time handoff and relevant
reserved-memory information are traced.

The `reserved-memory` node declares two address cells and two size cells
(`#address-cells = <2>`, `#size-cells = <2>`) and an empty `ranges`
property. The following entries were observed in the decompiled main tree:

| Region | Base address | Size | Notes |
|---|---:|---:|---|
| `hyp_region` | `0x85700000` | 6 MiB | `removed-dma-pool`, `no-map` |
| `xbl_aop_mem` | `0x85E00000` | 0x1FF000 bytes | `removed-dma-pool`, `no-map` |
| `smem_region` | `0x86000000` | 2 MiB | `removed-dma-pool`, `no-map` |
| `pil_modem_mem` | `0x8B000000` | 132 MiB | `removed-dma-pool`, `no-map` |
| `pil_video_mem` | `0x93400000` | 5 MiB | `removed-dma-pool`, `no-map` |
| `pil_adsp_mem` | `0x95700000` | 30 MiB | `removed-dma-pool`, `no-map` |

These are reserved regions, not a complete physical RAM map and not memory
that a new kernel may freely allocate. Other reserved entries exist; the
table is a selection of examples, not an exhaustive inventory. The
`memory-region` properties on Qualcomm peripheral nodes reference reserved
regions and do not, by themselves, describe all installed RAM.

## PSCI status

The main tree contains a top-level `psci` node:

```dts
psci {
    compatible = "arm,psci-1.0";
    method = "smc";
};
```

This declares the PSCI 1.0 binding and specifies the SMC conduit: the
non-secure OS requests PSCI services through Secure Monitor Calls. The CPU
nodes also specify `enable-method = "psci"`. This is useful boot-chain
evidence, but it does not prove which individual PSCI function IDs are
implemented, that every call succeeds, or that XNU can safely use the
interface on this device. Those details require authoritative firmware
documentation or carefully controlled runtime testing.

## Implications for platform bring-up research

1. Preserve and parse the original FDT without rewriting it.
2. Inspect all three DTBO overlays and determine which overlays are selected
   for this exact device/firmware configuration.
3. Trace the bootloader's final device-tree fixups, especially memory,
   reserved-memory, chosen, and firmware handoff data.
4. Research the PSCI 1.0 SMC interface and determine the supported function
   set and boot-time calling requirements before considering CPU bring-up.
5. Document GICv3 distributor/redistributor regions, interrupt routing,
   timer PPI assignments, and address-cell translation carefully.
6. Only after these facts are established should a platform-specific
   initialization design be proposed.

## Important limitations

- These findings are offline observations from stock firmware, not runtime
  measurements.
- The decompiled DTS emitted warnings from `dtc`; those warnings do not mean
  the DTB extraction failed. Preserve the original binary as the authoritative
  input and investigate each warning before changing anything.
- GIC register addresses and other `reg` tuples must be interpreted using
  the parent bus's address/size-cell rules and ranges. Do not assume that a
  printed DTS tuple is a CPU physical address without decoding its bus.
- No XNU boot support, board support package, interrupt driver, timer driver,
  or working hardware initialization is claimed here.

## CPU cluster map

The main device tree's `cpu-map` groups the eight CPU phandles into two
clusters:

- `cluster0`: six cores, referencing CPU phandles `0x11` through `0x16`.
- `cluster1`: two cores, referencing CPU phandles `0x17` and `0x18`.

This agrees with the CPU-node capacity split above: CPU0–CPU5 have
`capacity-dmips-mhz = <0x400>`, while CPU6–CPU7 have
`<0x6cc>`. The map establishes the six-plus-two grouping, but does not by
itself identify the exact ARM core models.

### Frequency-table caution

The nearby `operating-points-v2` tables shown in the inspected excerpt are
referenced by Qualcomm CPU-to-LLCC and CPU-to-DDR bandwidth devices
(`qcom,cpu-cpu-llcc-bw` and `qcom,cpu-llcc-ddr-bw`). Their `opp-hz`
values are bandwidth/interconnect operating points, not proof of CPU core
frequencies. CPU frequency limits and OPP tables must be located through
the CPU nodes' own `operating-points-v2` references and their referenced
tables before recording CPU clock speeds.
