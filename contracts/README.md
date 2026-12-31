# S2 — Contracts

One thin in-house C-ABI contract per capability slot. Authorized by Robert on Dec 30, 2026.

## The pattern

- **C ABI, C99-compatible headers.** Plain structs and free functions; no C++ types, no STL, no exceptions across the boundary. (BobCore, extracted from bobfilez, is the in-house precedent for this shape.)
- **One provider per slot, behind the contract.** A combination binds to the contract, never to an upstream API. Swapping a provider means writing a new adapter, not touching consumers.
- **Adapters are thin.** An adapter maps the contract's types and conventions onto one pinned upstream (or an in-house implementation) and nothing more. Provider pins live in the S1 collections; the adapter names its provider and pin.
- **Revisions are numbered and named in manifests.** A contract change that alters semantics bumps its revision. A manifest records the contract revision per slot; assembly requires revision coherence across the combination (spec rule R3).
- **Conventions are part of the contract.** Memory ownership, coordinate handedness, matrix layout, units, and error behavior are stated in the header, not left to provider habit. Where providers disagree, the contract picks one and the adapter converts.
- **A contract is a draft until an adapter compiles against it.** Headers land first, labeled with their revision; the first adapter is what promotes a contract from draft to load-bearing, and the header says which state it is in.

## Landed

| Contract | Revision | State | Provider (first) |
|---|---|---|---|
| `boblibs_math.h` — math (vectors, matrices, quaternions) | 1 | rev 1 — GLM adapter compiled, contract test ALL PASS (Dec 30, 2026) | GLM, via adapter (`adapters/glm/`) |
| `boblibs_ecs.h` — ecs (world, entities, POD components, iteration) | 1 | DRAFT — flecs ruled canonical Dec 30, 2026; adapter drafted, build awaiting Robert's go-ahead (flecs clone flagged by the environment's execution-risk check) | flecs, via adapter (`adapters/flecs/`, uncompiled) |

## Queued (in manifest-exercise order)

render.2d / render.gpu · physics.2d / physics.3d · audio · script · ecs (held: provider question open, see the repository README) · asset.pipeline · anim (held: written against the in-house implementation, per the Dec 30, 2026 ruling) · nav · storage · net · ui.
