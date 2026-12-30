# S3 — Combination manifests

Machine-readable manifests that assemble capability slots + providers + a platform/distribution target into combinations (engines and other assemblies), per the boblibs architecture spec §6. License closure and footprint budgets are checked at assembly time; a manifest names the S2 contract revision for every slot it binds.

## Filed here

| Manifest | Profile | Validation state (Dec 29, 2026, hand-checked against spec rules R1–R6) |
|---|---|---|
| `engine-2d.yaml` | engine-2d | VALID as a manifest; license closure effective LGPL-2.1 via libsndfile (an Opus swap would clear it) |
| `engine-2.5d.yaml` | engine-2.5d | VALID as designed, but written with an invented `extends:` overlay — the spec's format has no inheritance (hole H4, fix queued in the spec revision) |
| `engine-photo.yaml` | engine-photo | Was NOT assembleable on Dec 29 (finishing-chain rule R6: no LOD provider pinned; anim slot empty). The LOD provider (meshoptimizer) was pinned Dec 29 and the anim slot was ruled in-house Dec 30, 2026; the manifest is **not yet re-validated** against those changes |

The full validation record — rules applied line by line, and the seven spec holes (H1–H7) these examples exposed — lives with the source document, `BOBLIBS-EXAMPLE-MANIFESTS.md`, held by the BDK hub lane alongside the architecture spec. These YAML files are the S3 working copies; the validation record is not duplicated here.
