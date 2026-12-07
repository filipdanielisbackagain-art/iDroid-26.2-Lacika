# Bootloader research

This directory is reserved for boot protocol documentation, loader experiments, and project-authored code.

Before implementing a loader, document the actual boot stages and supported handoff interfaces for the exact target firmware. Do not assume the phone has a PC-style UEFI firmware environment.

Initial work should be host-side or emulator-based. Physical-device experiments require a verified recovery route and documented safety review.
