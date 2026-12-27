// MGSBombEntity_update: casts a ray five units straight down from the bomb. With no hit the timer becomes -1;
// with a hit it runs down by game_pictureTime when its flag is set.
#include "game/entity/MGSBombEntity.h"

typedef float Vec __attribute__((vector_size(16)));
struct RayHit {
    u8 pad0[0x2C];
    bool hit;
    u8 pad2D[3];
} __attribute__((aligned(16)));
extern f32 game_pictureTime;
extern "C" void LineHit_constructAnyRadius(RayHit *, s128, s128, s32, f32, s32, s32);
extern "C" void MGSBombEntity_update(MGSBombEntity *self)
{
    RayHit hit;
    /* matching device: build the unit up vector from vf0. */
    register Vec unit asm("vf0");
    Vec start = self->place;
    Vec offset;
    offset = __builtin_mips5900_vsub(13, unit, unit, offset);
    offset = __builtin_mips5900_vaddbc(2, unit, unit, 8, offset);
    offset = __builtin_mips5900_vmulf(15, offset, 5.0f, offset);
    Vec end = __builtin_mips5900_vsub(15, start, offset, start);
    LineHit_constructAnyRadius(&hit, (s128)start, (s128)end, 0, 0.0f, 0, 0);
    if (!hit.hit)
        self->timer = -1.0f;
    else if ((bool)!((u8)self->flags & 1))
        return;
    else
        self->timer -= game_pictureTime;
}
