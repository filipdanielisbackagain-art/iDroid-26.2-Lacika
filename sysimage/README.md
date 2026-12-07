# System image research

This directory is reserved for scripts and documentation that define a future experimental system-image layout.

## Planned responsibilities

- Describe the filesystem and boot-artifact layout.
- Record required partitions, image formats, and size constraints only after they are verified.
- Keep image creation reproducible and separate from device flashing.
- Validate every generated artifact before it is used.

## Current status

No bootable iDroid system image is provided here. This project has not established a working XNU boot path on the Moto G60. Do not flash experimental images to a personal device. Never place proprietary Apple restore images, firmware, or signing material in this repository.
