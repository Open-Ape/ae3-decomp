#include "common.h"
#include "game/entity/BreathEntity.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (xy pair first, zw kept as u128, as wipe_drawPicture) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

void EntityOwnedEffectList_draw(void *);
void EntityTransform_drawBox(void *, u128, s32);

void BreathEntity_draw(BreathEntity *self)
{
    u128 v;
    EntityOwnedEffectList_draw((u8 *)&self->states[0]);
    v = MakeVec4(1.0f, 1.0f, 0.0f, 1.0f);
    EntityTransform_drawBox((u8 *)&self->start.position, v, 0);
    EntityTransform_drawBox((u8 *)&self->middle.position, v, 0);
    EntityTransform_drawBox((u8 *)&self->end.position, v, 0);
}
