# iDroid IOKit compatibility layer

## Status

**Research scaffold only.** This directory is reserved for project-authored IOKit compatibility code and driver-facing interfaces. It does not currently implement Apple's complete IOKit framework, and it is not yet connected to a bootable XNU kernel.

## Why this exists

XNU includes Apple's IOKit framework and kernel-side driver infrastructure. A non-Apple ARM64 platform cannot assume that Apple's complete platform drivers or private Apple-specific services exist on a Qualcomm Android phone.

This project will investigate a small, explicit compatibility layer that supplies only the interfaces required by our own drivers and the selected XNU integration. It will be designed around the Moto G60 (hanoip / SM7150), not copied wholesale from another device port.

## Planned layout

- `include/` — project-owned public headers and minimal interfaces.
- `compat/` — narrowly scoped compatibility implementations or stand-ins.
- `platform/` — Moto G60-specific IOKit-facing glue.
- `drivers/` — project-owned driver adapters that use the compatibility interfaces.

The layout may change as the architecture is validated.

## Initial engineering rules

1. Keep Apple's pristine XNU checkout in `third_party/xnu/`; do not edit it in place.
2. Keep any XNU-derived patches separate and preserve the Apple Public Source License 2.0 notices and obligations.
3. Do not copy HakiOS source files into this repository without reviewing their exact license, provenance, and compatibility. Prefer independently written implementations from documented interfaces.
4. Do not invent hardware addresses, interrupt numbers, clocks, power rails, or firmware names. Derive them from reliable device-tree, kernel-source, or runtime evidence.
5. Keep unavailable services explicit: return a documented unsupported result rather than pretending a driver works.
6. Build and test components in isolation before connecting them to kernel startup.

## First targets

- Define the minimum object, service, and registry abstractions needed by the first driver experiments.
- Document the boundary between upstream XNU IOKit and this project's compatibility layer.
- Start with non-destructive discovery and logging; do not write to device hardware until the relevant register map and safety conditions are verified.

## Current limitations

- No IOKit compatibility implementation is complete.
- No Moto G60 IOKit driver is complete.
- No XNU kernel build or phone boot is claimed.
