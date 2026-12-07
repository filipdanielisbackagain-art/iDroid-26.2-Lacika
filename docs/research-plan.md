# Research plan

## Stage 0 — Repository and feasibility

- [x] Establish project identity and initial documentation.
- [x] Document the ARM64 development-host requirements and Termux research setup.
- [x] Add environment-check and upstream XNU fetch scripts.
- [ ] Run the environment check on the actual development host.
- [ ] Record exact Moto G60 variant, bootloader state, firmware build, and partition layout.
- [ ] Inventory available host-side build tools.
- [ ] Create a source and license inventory.
- [ ] Define a reproducible experiment log format.

## Stage 1 — Platform understanding

- [ ] Document the device boot chain from boot ROM through Android boot stages.
- [ ] Identify available UEFI or firmware interfaces; do not assume UEFI is present.
- [ ] Map CPU, interrupt controller, timer, memory, storage, display, and power interfaces.
- [ ] Record verified hardware addresses only from trustworthy device sources.

## Stage 2 — XNU feasibility

- [x] Document upstream XNU provenance and integration workflow.
- [ ] Fetch XNU on the development host and record the full upstream commit SHA.
- [ ] Read the license and build instructions at that exact revision.
- [ ] Review supported architectures and required platform abstractions.
- [ ] Identify missing platform-specific code for SM7150.
- [ ] Build upstream components on a supported host configuration where possible.
- [ ] Keep any experimental platform work isolated from upstream source.

## Stage 3 — Boot and emulation experiments

- [ ] Define a documented loader-to-kernel interface.
- [ ] Prototype in an emulator or other controlled environment.
- [ ] Capture serial/debug output and test failure handling.
- [ ] Do not claim physical-device boot until independently reproduced.

## Stage 4 — Darwin user space

- [ ] Study launchd, system libraries, filesystems, and required kernel interfaces.
- [ ] Determine which Darwin components can be built or obtained legally.
- [ ] Document missing dependencies and compatibility gaps.

## Stage 5 — iOS compatibility research

- [ ] Study public, legally available information about iOS 26.2 requirements.
- [ ] Identify dependencies beyond the open-source Darwin/XNU base.
- [ ] Document signing, trust, driver, hardware, and proprietary component constraints.
- [ ] Do not redistribute Apple firmware or proprietary components.

**Status rule:** A checkbox is marked complete only when the result and supporting evidence are committed to the repository.
