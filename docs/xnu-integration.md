# XNU source integration

## Upstream project

The source of record is Apple's public XNU repository:

https://github.com/apple-oss-distributions/xnu

XNU is a hybrid kernel combining Mach, BSD components, and IOKit. The upstream project documents ARM64 as a supported architecture family, but that does **not** mean the Moto G60's SM7150 platform is supported.

## Fetch the source

From the root of this repository:

```sh
bash scripts/fetch-xnu.sh
```

The script clones the upstream repository into `third_party/xnu/` without copying Apple's source into this project's own source tree. It prints the exact checked-out commit. The downloaded checkout is intentionally ignored by this repository.

To inspect a particular upstream branch or tag:

```sh
bash scripts/fetch-xnu.sh <branch-or-tag>
```

For reproducible research, record the resulting full commit SHA in your experiment notes. Do not rely on a moving branch name when comparing build results.

## Source areas to study

| Upstream area | Research focus |
| --- | --- |
| `osfmk/` | Mach kernel, scheduling, VM, IPC |
| `bsd/` | BSD system interfaces and kernel services |
| `pexpert/` | Platform-dependent initialization and interfaces |
| `iokit/` / `libkern/` | Driver framework and kernel C++ support |
| `libsa/` | Kernel bootstrap support |
| `config/` | Exported API and platform configuration |
| `makedefs/` | Build rules and configuration |

Directory names and implementation details can vary by upstream revision; inspect the checked-out tree rather than assuming a fixed layout.

## Build constraints

Apple's upstream build instructions use the XNU make system with an SDK and architecture/kernel configuration settings. External developers must follow the matching upstream prerequisites, including Xcode, SDK, dependencies, and (for applicable Apple-silicon builds) the matching KDK.

The upstream README gives the general form:

```sh
make SDKROOT=<sdkroot> ARCH_CONFIGS=<arch> KERNEL_CONFIGS=<variant>
```

An ARM64 setting is only an architecture selection. It is not a Moto G60 product configuration, and it does not supply missing SM7150 platform code, boot support, interrupt handling, memory setup, timers, or drivers. Do not treat a successful generic ARM64 build as a bootable phone kernel.

## Porting boundary

Keep project-specific work separate from pristine upstream source. Prefer documented patches or a maintained patch series. Preserve all upstream license and copyright notices. XNU source retains its upstream Apple Public Source License terms; the root Apache-2.0 license does not replace them.

## First integration tasks

- [ ] Fetch and record an exact upstream XNU commit.
- [ ] Read the license and build instructions at that commit.
- [ ] Inventory architecture and platform configuration files.
- [ ] Identify the actual boot entry and handoff requirements.
- [ ] Map missing SM7150 platform dependencies.
- [ ] Establish a supported host build before attempting platform changes.
- [ ] Keep all build results and failures reproducible.
