# boblibs

**The general library of the BDK family** — the composable library system inside BDK (Bob Development Kit), a program of United Beats Technology Company (United Beats LLC).

## Names and placement — settled Dec 30, 2026

Robert's ruling (Dec 30, 2026) settled the family's library names, open since Dec 19, 2026:

- **boblibs** — the general library (this repository: the contract layer and the combination manifests for the whole family).
- **bobsgamelibs** — the game library (the former `bobgamelib` repository, renamed the same day; the old name redirects).
- Both live **inside BDK**, alongside the layers that consume them (bobtk, blang, bobwm, bobos). BDK is the umbrella; nothing was renamed away.

## The three strata (architecture spec, Dec 22, 2026)

- **S1 — reference collections.** The 25 BDK category repositories hold each domain's major libraries as pinned reference submodules. The gitlink SHA is the version. This repository does not replace them.
- **S2 — the contract layer (this repository's `contracts/`).** One thin in-house C-ABI contract per capability slot; providers sit behind contracts so combinations never bind to an upstream's API directly. **Authorized by Robert on Dec 30, 2026** ("contract authorize") — before that date the layer was design-only. Contracts land slot by slot, each at a numbered revision; a combination manifest names the contract revisions it was validated against.
- **S3 — combinations and profiles (this repository's `manifests/`).** Machine-readable manifests that assemble slots + providers + a platform/distribution target into engines and other combinations, with license closure and footprint budgets checked at assembly time.

## Status — Dec 30, 2026

First S2 increment landed the day of authorization: the contract pattern (`contracts/README.md`) and the first contract (`contracts/boblibs_math.h`, revision 1, provider: GLM via adapter). Remaining slots are queued in the order the validated example manifests exercise them. Contract headers are design artifacts until a provider adapter compiles against them — no adapter has been built yet, and nothing here claims otherwise.

Two slot decisions on record:

- **anim — built in-house** (Robert, Dec 30, 2026), taking inspiration from upstream. ozz-animation stays pinned in bobsgamelibs as the reference/inspiration for that work; the anim contract will be written against the in-house implementation's shape, not ozz's API. This supersedes the Dec 29, 2026 pin-as-provider ruling for the anim slot. (nav and the LOD provider were not addressed by the Dec 30 ruling; their Dec 29 pins stand.)
- **ecs — OPEN.** flecs is pinned in bobsgamelibs (promoted from ssmp, Dec 29, 2026) and is the only ECS in the family tree, but whether flecs becomes *the* canonical ecs provider — the one the ecs contract is written against — is Robert's question, asked Dec 30, 2026 and not yet ruled. The ecs contract is therefore not written yet.

Program record: the BDK split registry and `BOBLIBS-ARCHITECTURE-SPEC.md`, held by the BDK hub lane.

## License

No LICENSE file in this repository as of Dec 30, 2026 (the BDK family license is a separate open ruling). Pinned upstreams carry their own licenses in their own trees; combination manifests compute license closure before assembly.
