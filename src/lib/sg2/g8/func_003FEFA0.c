#include "common.h"

typedef struct Sg2Voice {
    u32 flags;
    u8 pad[0x94];
    u32 a, b;
    u8 tail[0x48];
} Sg2Voice;

Sg2Voice *func_00400920(s32);
s32 func_00400900(s32);

void func_003FEFA0(s32 voice, s32 value)
{
    Sg2Voice *v = func_00400920(voice);
    if (func_00400900(voice)) {
        f32 x;
        if (value) {
            x = (f32)value;
            x *= (20.0f / 127.0f);
        } else {
            x = 0.0f;
        }
        v->a = (u32)x;
        if (x != 0.0f && (f32)v->b != 0.0f)
            v->flags |= 0x800;
        else
            v->flags &= ~0x800;
    }
}
