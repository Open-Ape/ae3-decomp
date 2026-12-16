// func_001E2560: allocates and initialises a 0x50-byte object holding three 128-bit vectors
// (built by func_0044BD3C from four floats), a flag byte, a float and a scale, and stores it in *out.
#include "common.h"

typedef struct {
    s128 v0;
    s128 v1;
    u8 flag;
    u8 pad21[3];
    f32 f24;
    u8 pad28[8];
    s128 v3;
    f32 f40;
    u8 pad44[0xC];
} Obj001E2560;

void *func_0041B800(s32 size);
s128 func_0044BD3C(f32, f32, f32, f32);

void func_001E2560(Obj001E2560 **out)
{
    f32 one = 1.0f;
    Obj001E2560 *o = func_0041B800(0x50);
    o->v0 = func_0044BD3C(one, one, one, one);
    o->v1 = func_0044BD3C(one, one, one, one);
    o->flag = 0;
    o->f24 = 0.0f;
    o->v3 = func_0044BD3C(o->f24, o->f24, o->f24, o->f24);
    o->f40 = one;
    *out = o;
}
