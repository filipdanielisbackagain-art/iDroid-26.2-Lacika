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
├── bootloader/
├── configs/
├── darwin/
├── devices/hanoip/
├── docs/
│   ├── arm64-development-environment.md
│   ├── boot-chain.md
│   ├── research-plan.md
│   ├── third-party-licenses.md
│   └── xnu-integration.md
├── drivers/
├── scripts/
│   ├── check-arm64-env.sh
│   ├── fetch-xnu.sh
│   └── setup-termux.sh
├── soc/sm7150/
├── tools/
├── uefi/
├── userland/
└── xnu/
```

## Getting started

For a Termux source-research environment:

```sh
bash scripts/setup-termux.sh
bash scripts/check-arm64-env.sh
bash scripts/fetch-xnu.sh
```

**Important:** Termux on Android is useful for source inspection and host-side tooling, but it is not a documented upstream XNU build host. Apple's upstream build process requires the appropriate Apple SDK and build dependencies; consult [ARM64 development environment](docs/arm64-development-environment.md) and [XNU integration](docs/xnu-integration.md).

## Development status

**Current stage: ARM64 environment setup and upstream XNU integration research.**

No successful XNU boot, Darwin user-space boot, Moto G60 hardware support, or iOS 26.2 compatibility is claimed. Each capability will be marked supported only after reproducible tests and evidence are documented.

See:
- [Research plan](docs/research-plan.md)
- [Boot-chain overview](docs/boot-chain.md)
- [ARM64 development environment](docs/arm64-development-environment.md)
- [XNU source integration](docs/xnu-integration.md)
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
