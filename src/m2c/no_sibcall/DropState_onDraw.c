#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* the game's Vec4(x, y, z, w) (zw pair first, as boss_Blue2_stateCaught) */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

s32 isDebugDisplayOn(void *);
void EntityTransform_drawBox(void *, u128, s32);

typedef struct {
    u8 pad[0x14];
    u8 *model;
} DropState;

void DropState_onDraw(DropState *self)
{
    if (isDebugDisplayOn(self) != 0) {
        EntityTransform_drawBox(self->model + 0x120, MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), 0);
    }
}
