# Driver research

This directory tracks hardware-driver requirements and implementation status.

## IOKit compatibility layer

The project-owned IOKit compatibility research lives in [iokit/](iokit/README.md). It is intended to provide only the interfaces required by this project's own drivers; it is not a copy of Apple's complete IOKit framework.

See [the IOKit architecture plan](../docs/iokit-architecture.md) for the proposed separation between upstream XNU, compatibility code, and Moto G60-specific drivers.

## Potential driver areas

- Display and framebuffer
- Touchscreen
- Storage
- GPU
- Audio
- Wi-Fi and Bluetooth
- USB
- Power and thermal management
- Sensors

For each driver, document the hardware interface, existing upstream support, license, dependencies, and test evidence. A directory name does not imply that a driver exists or works.
