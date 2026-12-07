# iDroid-26.2-Lacika

**Independent OS development and research for ARM64, Darwin/XNU, and experimental iOS compatibility.**

iDroid-26.2-Lacika is an open-source operating-system research project targeting the Motorola Moto G60 (**hanoip**, Qualcomm **SM7150 / Snapdragon 732G**). The project investigates low-level boot infrastructure, ARM64 kernel bring-up, Apple's open-source XNU and Darwin components, and the technical requirements for compatibility with genuine iOS 26.2 software.

This repository is an engineering workspace—not a bootable iOS image, Android launcher, simulator, or claim of existing iOS compatibility.

## Project goals

- Study and document the ARM64 boot process and platform requirements.
- Establish a reproducible development and test environment.
- Research UEFI-based boot flows and safe kernel handoff.
- Evaluate XNU source compatibility and the work required for a new platform port.
- Investigate the Darwin user-space environment and its dependencies.
- Document Moto G60 hardware, firmware interfaces, and driver requirements.
- Explore iOS 26.2 compatibility only where technically and legally possible.

## Target platform

| Item | Target |
| --- | --- |
| Device | Motorola Moto G60 |
| Device codename | hanoip |
| SoC platform | Qualcomm SM7150 |
| Commercial SoC name | Snapdragon 732G |
| CPU architecture | ARM64 |
| GPU | Qualcomm Adreno 618 |
| Known Android baseline | Android 12 (device-specific firmware) |

Hardware details must be verified against the exact device variant and firmware before implementation.

## Repository layout

```text
.
├── bootloader/       # Boot protocol and loader research
├── configs/          # Project and target configuration
├── darwin/           # Darwin integration notes and experiments
├── devices/hanoip/   # Moto G60 platform documentation
├── docs/             # Architecture, plans, and test records
├── drivers/           # Driver research and implementation
├── scripts/           # Reproducible development helpers
├── soc/sm7150/        # Qualcomm platform research
├── tools/             # Host-side development tools
├── uefi/              # UEFI research and integration
├── userland/          # Darwin user-space research
└── xnu/               # XNU source integration and porting notes
```

## Development status

**Current stage: project scaffolding and feasibility research.**

No successful XNU boot, Darwin user-space boot, Moto G60 hardware support, or iOS 26.2 compatibility is claimed. Each capability will be marked supported only after reproducible tests and evidence are documented.

See:
- [Research plan](docs/research-plan.md)
- [Boot-chain overview](docs/boot-chain.md)
- [Moto G60 target notes](devices/hanoip/README.md)
- [Qualcomm SM7150 notes](soc/sm7150/README.md)

## Safety and scope

Early experiments should use source review, host-side builds, and emulation where practical. Do not flash experimental boot components to a daily-use phone. Device testing requires a verified recovery path, known-good firmware, backups, and a clear understanding of partition and bootloader behavior.

Apple firmware, proprietary iOS components, private signing keys, and copyrighted restore images are not included. Obtain software only through legitimate channels and follow its applicable terms. Open-source XNU code retains its own license and notices; see [third-party licensing](docs/third-party-licenses.md).

## Contributing

Research notes, reproducible build instructions, hardware observations, and carefully reviewed code are welcome. Read [CONTRIBUTING.md](CONTRIBUTING.md) before submitting changes.

## Disclaimer

iDroid-26.2-Lacika is an independent community research project and is not affiliated with, endorsed by, or sponsored by Apple Inc. or Motorola Mobility LLC. Apple, iOS, Darwin, and related marks belong to their respective owners. The project name does not imply official Apple support or compatibility.

## License

Original project-authored material is offered under Apache-2.0 unless a file states otherwise. Third-party components retain their own licenses. See [LICENSE](LICENSE) and [docs/third-party-licenses.md](docs/third-party-licenses.md).
