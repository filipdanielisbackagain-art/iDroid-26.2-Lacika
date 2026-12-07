# IOKit compatibility architecture

## Goal

Develop a project-owned IOKit compatibility layer for the iDroid XNU research port, inspired by the architectural separation used by HakiOS. The goal is not to recreate all of Apple's IOKit APIs. It is to identify and implement the smallest set of interfaces needed by the project's own drivers and the chosen XNU revision.

## Reference research

The HakiOS kernel repository separates board drivers and IOKit stand-ins under `drivers/iokit/`. Its public tree includes board-facing components and small compatibility implementations. This is a useful architectural reference, not a device-driver drop-in: HakiOS targets different hardware and its code must be reviewed file by file before any reuse.

Reference:
- https://github.com/oosexgang/hakios-xnu-kernel
- https://github.com/oosexgang/hakios-xnu-kernel/tree/common/drivers/iokit

## Three distinct layers

### 1. Upstream XNU

The pristine source remains in the ignored local checkout `third_party/xnu/`. Do not mix project code into that directory.

### 2. Compatibility layer

Project-owned code under `drivers/iokit/` may provide narrowly scoped stand-ins or adapters for framework interfaces needed by our drivers. Every interface must be traced to the exact XNU revision and its headers/ABI expectations.

### 3. Device drivers

Moto G60-specific drivers belong in device/platform areas and must consume documented interfaces. The compatibility layer must not contain guessed SM7150 register values or pretend that unrelated Qualcomm drivers are interchangeable.

## Proposed initial layout

```text
drivers/
  iokit/
    include/       # project-owned interface headers
    compat/        # minimal compatibility implementations
    platform/      # hanoip-specific integration glue
    drivers/       # project-owned driver adapters
```

This is a proposed organization, not an assertion that these components already exist.

## Development sequence

1. Pin and record the XNU revision used for each experiment.
2. Inventory the actual IOKit classes, symbols, and headers required by the selected kernel configuration.
3. Separate public upstream interfaces from private or platform-specific dependencies.
4. Define the minimum project-owned interfaces and document unsupported operations.
5. Add host-side unit tests for data structures and logic that can be tested without hardware.
6. Implement one low-risk discovery/logging path before adding hardware control.
7. Add platform drivers only after validating device-tree resources, interrupts, clocks, regulators, DMA constraints, and firmware requirements.
8. Integrate with XNU only on a supported build host and keep a reproducible patch series.

## Licensing and provenance

- Apple's XNU and any modifications derived from it retain the Apple Public Source License 2.0 terms and notices.
- HakiOS files retain their own repository license and notices. Do not copy code until the exact license and provenance of each file have been checked.
- New independently authored project code must carry the license selected for this repository and must not imply that it is Apple's implementation.
- Do not add proprietary Apple operating-system images, signing keys, certificates, or vendor firmware to the repository.

## Current status

This document and the directory scaffold are planning artifacts. The project does not yet have a functioning IOKit compatibility layer, integrated drivers, a built XNU kernel, or a successful Moto G60 boot.
