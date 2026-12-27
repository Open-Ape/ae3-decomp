#ifndef GAME_BOSSES_ENTITY_HANDLE_H
#define GAME_BOSSES_ENTITY_HANDLE_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/entity.h"

struct EntityHandle;

extern "C" {
void EntityHandle_constructOrEmpty(EntityHandle *self, Entity *object) throw();
void EntityHandle_copy_construct(EntityHandle *self, const EntityHandle *other) throw();
void EntityHandle_destruct(EntityHandle *self) throw();
s32 EntityHandle_isValid(const EntityHandle *self);
Entity *EntityHandle_get(EntityHandle *self);  /* the object; 0 once it is gone */
}

/* A counted reference to an object that may die meanwhile. */
struct EntityHandle {
    Entity *object;
    s32 generation;         /* of the table of all objects; an older one makes the handle invalid */

    EntityHandle(Entity *target) { EntityHandle_constructOrEmpty(this, target); }
    EntityHandle(const EntityHandle &other) { EntityHandle_copy_construct(this, &other); }
    ~EntityHandle() throw() { EntityHandle_destruct(this); }
};

#endif
