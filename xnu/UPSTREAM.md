# XNU upstream tracking

- Canonical upstream: https://github.com/apple-oss-distributions/xnu
- Local checkout path: `third_party/xnu/` (created by `scripts/fetch-xnu.sh`)
- Revision policy: record the full 40-character commit SHA for every experiment.
- License: retain the exact upstream license and notices from the checked-out revision.

No upstream source is vendored in this repository yet. The fetch script obtains it separately so its license, provenance, and revision remain explicit.
