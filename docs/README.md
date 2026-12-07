# Project documentation

Documentation is the source of truth for architecture decisions, hardware findings, build instructions, test evidence, and known limitations.

## Documentation rules

- Separate verified observations from hypotheses.
- Record exact device model, firmware/build fingerprint, tool versions, and commands for hardware tests.
- Link upstream sources and record exact revisions.
- Document failed experiments as well as successful ones.
- Never claim a component works without reproducible evidence.

## Hardware research

- [Hanoip device-tree research](hanoip-device-tree-research.md) — observations decoded from the stock Moto G60 firmware, including CPU, PSCI, GICv3, timer, and unresolved memory-map questions.
- [Hanoip Apple SecureDT research](hanoip-apple-securedt-research.md) — the Apple XNU tree layout, property encoding, SecureDTInit handoff, and conversion requirements.

See the research plan, boot-chain notes, ARM64 environment guide, XNU integration guide, and IOKit architecture notes in this directory.
