# XNU

This directory is reserved for XNU source integration notes, patches authored for this project, and reproducible build experiments.

## Upstream source

Apple publishes XNU source at:

https://github.com/apple-oss-distributions/xnu

Before importing source:
1. Select and record an exact upstream tag or commit.
2. Read the license at that revision.
3. Preserve copyright and license notices.
4. Document source modifications separately.
5. Do not imply that upstream XNU already supports the Moto G60.

## Current status

No Moto G60 XNU port or successful device boot is claimed. Platform support requires substantial architecture, interrupt, memory, timer, driver, and boot integration work.
