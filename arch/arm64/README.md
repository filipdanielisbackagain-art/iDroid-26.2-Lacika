# ARM64 architecture layer

This directory is reserved for architecture-specific code and documentation owned by this project.

## Planned areas

- `boot/`: ARM64 boot handoff research and entry-point experiments.
- `include/`: project-owned architecture headers.
- `kernel/`: architecture integration glue, if required.
- `tools/`: architecture inspection and validation utilities.

Upstream XNU ARM64 implementation remains in the separately fetched upstream checkout under `third_party/xnu/`. Do not copy upstream files here without preserving their license and recording provenance.

ARM64 support in upstream XNU does not imply support for the Moto G60 or its Qualcomm SM7150 platform.
