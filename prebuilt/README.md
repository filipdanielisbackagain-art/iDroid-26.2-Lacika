# Prebuilt artifacts

This directory documents the policy for optional prebuilt development artifacts.

## Policy

- Prefer reproducible source builds over committing generated binaries.
- Do not commit large kernel, boot, filesystem, or system images here.
- Publish distributable experimental artifacts through GitHub Releases when appropriate.
- Every artifact must include its source commit, build environment, target, checksum, license information, and test status.
- Never distribute proprietary firmware, Apple restore images, private keys, or credentials.

## Current status

There are no official or bootable iDroid binaries in this directory.
