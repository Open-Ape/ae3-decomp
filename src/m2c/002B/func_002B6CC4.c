#include "common.h"

typedef struct {
    u8 pad[0x148];
    s32 active;
    f32 a[4];
    f32 b[4];
    f32 scale;
    u8 pad170[8];
    s32 flag;
} Obj;

extern f32 D_00692670[4];
extern f32 D_00692680[4];

void func_002B6CC4(Obj *o)
{
    f32 base = -0.04f;
    f32 scale;
    s32 i;

    if (o->flag != 0)
        base = 0.0f;
    scale = o->scale;
    for (i = 0; i < 4; i++) {
        o->a[i] = (D_00692670[i] + base) * scale;
        o->b[i] = D_00692680[i] * scale;
    }
    {
        f32 t = scale * 0.56f;
        o->scale = t;
        if (t <= 0.0001f) {
            o->scale = 0.0f;
            o->active = 0;
        }
    }
}
