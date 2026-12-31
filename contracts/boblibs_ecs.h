/***********************************************************************
* boblibs — S2 contract: ECS (entity/component storage + iteration)
* Revision: 1
*
* Status: DRAFT — no provider adapter compiled against it yet.
* First provider: flecs, via a thin adapter (see contracts/README.md).
* Canonical provider ruled by Robert, Dec 30, 2026: "Adopt flecs —
* write the ecs contract to its shape." The contract's shape follows
* flecs' model (world-scoped storage, entity ids, component data as
* typed byte blocks, query iteration) without exposing flecs types.
*
* Conventions:
*   - A world owns all storage; no hidden globals, no cross-world
*     handles. Entities and components are ids inside one world.
*   - Component data is caller-defined POD, registered with its size
*     and alignment. set copies the registered size in; get returns a
*     world-owned pointer valid until the next structural change to
*     that entity (add/remove/set/delete) — flecs semantics.
*   - Iteration callbacks receive component pointers the callback may
*     write through; structural changes during iteration are NOT
*     permitted (defer create/delete until after the loop).
*   - Systems (progress-driven) are a rev 2 candidate; rev 1 covers
*     immediate iteration, which the engine profiles exercise first.
***********************************************************************/
#ifndef BOBLIBS_ECS_H
#define BOBLIBS_ECS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BOBLIBS_ECS_REVISION 1

typedef struct bl_world_s bl_world;      /* opaque */
typedef uint64_t bl_entity;              /* 0 = invalid */
typedef uint64_t bl_component_id;        /* 0 = invalid */

/* Iteration callback: e has both components (c2 NULL in each1). */
typedef void (*bl_iter2_fn)(void* ctx, bl_entity e, void* c1, void* c2);

/* World lifecycle. Returns NULL on failure. */
bl_world* bl_world_create(void);
void      bl_world_destroy(bl_world* w);

/* Register a component type by name. Idempotent per name: returns
 * the existing id if the name is already registered with the same
 * size; 0 on a size conflict or failure. */
bl_component_id bl_world_register_component(bl_world* w, const char* name,
                                            size_t size, size_t alignment);

/* Entities. */
bl_entity bl_entity_new(bl_world* w);
void      bl_entity_delete(bl_world* w, bl_entity e);
int       bl_entity_is_alive(const bl_world* w, bl_entity e);

/* Component data. set copies size bytes from data (data may be NULL
 * to add-or-default-construct zeroed storage). get returns NULL when
 * the entity lacks the component. */
void       bl_entity_set(bl_world* w, bl_entity e, bl_component_id c, const void* data);
const void* bl_entity_get(const bl_world* w, bl_entity e, bl_component_id c);
void*      bl_entity_get_mut(bl_world* w, bl_entity e, bl_component_id c);
int        bl_entity_has(const bl_world* w, bl_entity e, bl_component_id c);
void       bl_entity_remove(bl_world* w, bl_entity e, bl_component_id c);

/* Iteration. each1 visits every entity having c1; each2 every entity
 * having both c1 and c2. Both return the number of entities visited. */
int bl_world_each1(bl_world* w, bl_component_id c1, bl_iter2_fn fn, void* ctx);
int bl_world_each2(bl_world* w, bl_component_id c1, bl_component_id c2, bl_iter2_fn fn, void* ctx);

#ifdef __cplusplus
}
#endif

#endif /* BOBLIBS_ECS_H */
