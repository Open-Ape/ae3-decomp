#include "common.h"
#include "game/entity/parts.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Partial layouts inferred from the virtual call and hit test. */
typedef struct { u8 pad[0x470]; u32 flags; } Actor;
typedef struct { u8 pad[0x14]; Actor *actor; } Self;
typedef struct { u8 pad[0x2C]; u8 hit; u8 pad2[3]; } __attribute__((aligned(16))) Hit;

extern s128 D_007128C0; /* "monkey" */
s32 AimList_rateInCone(Self *, Entity *, s128 *, s32, s32);
v4sf getAimPoint(Entity *);
void LineHit_construct(Hit *, s128, v4sf, s32, s32, s32);

/* Rates monkeys within reach and rejects those behind obstructions, skipping the visibility test in boss and Specter
 * areas. */
s32 CatchList_rateEntity(Self *self, Entity *obj, s128 *pos, s32 arg3)
{
    Hit hit;
    if (!obj->vtable->query(obj, D_007128C0))
        return 0;

    /* matching device: prepare the fifth argument before reloading self. */
    register s32 zero asm("t0") = 0;
    if (!AimList_rateInCone(self, obj, pos, arg3, zero))
        return 0;
    if (self->actor->flags & 0x80)
        return 1;
    LineHit_construct(&hit, *pos, getAimPoint(obj), 0, 2, 0);
    if (hit.hit)
        return 0;
    /* matching device: retain the branch around the successful return. */
    asm("");
    return 1;
}
