#include "common.h"

typedef struct {
    u8 pad0[0x120];
    f32 rate;
    u8 pad124[0x5C];
    f32 pos[4];
    f32 vel[4];
} Obj;

f32 func_001044B8(Obj *, s32);

void func_00497324(Obj *p)
{
    s32 i;

    if (func_001044B8(p, 1) == 0.0f) {
        p->pos[3] = 0.0f;
        p->pos[2] = 0.0f;
        p->pos[1] = 0.0f;
        p->pos[0] = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        p->pos[i] = p->pos[i] + p->vel[i] * *(f32 *)((u8 *)p + 0x120);
    }
}
