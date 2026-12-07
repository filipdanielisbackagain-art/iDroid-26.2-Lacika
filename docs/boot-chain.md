# Boot-chain research

This document describes a conceptual investigation path, not an implemented or verified boot sequence for the Moto G60.

## Questions to answer

1. What boot stages are used by the exact hanoip firmware?
2. Which stages are signed, and what verification rules apply?
3. Is a UEFI environment available, or would a compatible firmware/loader layer need to be developed?
4. What memory map and device descriptions are available to a later-stage kernel?
5. What interfaces would a kernel loader need to provide?
6. How can logs and recovery be maintained during experiments?

## Conceptual stages

```text
Device boot ROM
    |
Vendor boot chain and verified boot
    |
Documented handoff / experimental loader
    |
Kernel entry and platform initialization
    |
Device drivers and system services
    |
Darwin user-space experiments
```

The diagram is intentionally generic. It must not be interpreted as proof that the Moto G60 accepts a custom UEFI loader or XNU kernel.

## Required evidence

For every proposed stage, record its source, firmware version, relevant interfaces, assumptions, and test evidence. Never publish guessed physical addresses or undocumented flashing instructions as facts.
