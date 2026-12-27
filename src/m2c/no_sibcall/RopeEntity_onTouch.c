#include "common.h"
#include "game/entity/RopeEntity.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */

typedef int Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
void EntityStateMachine_onTouch(void **, s32, s32, s128);
s32 entity_existsAndIsPlayer(s32);

static inline s128 point(s128 v)
{
    s128 packed;
    /* matching device: pack the homogeneous coordinate from a scalar. */
    __asm__("ppacw %0,%1,%2" : "=r"(packed) : "r"(0x3F800000), "r"(v));
    s128 zw = (s128)__builtin_mips5900_prot3w((Vec)packed);
    return (s128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

void RopeEntity_onTouch(RopeEntity *self, s32 key, s32 unused, s32 id, s128 position)
{
    s128 pos = point(position);

    if (entity_existsAndIsPlayer(key)) {
        if (id == 120) {
            self->playerNear = 1;
        } else if (id == 140) {
            self->playerAround = 1;
        } else {
            self->touchedSegment = id - 100;
            if (self->touchTime > 0.2f)
                EntityStateMachine_onTouch(self->states, key, id, pos);
        }
    }
}
