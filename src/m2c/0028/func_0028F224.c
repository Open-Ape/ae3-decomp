#include "common.h"

typedef struct {
    u8 pad0[0x20];
    f32 m20;
    u8 m24[0xC];
    u8 m30[1];
} Curve;

typedef struct {
    Curve *m0;
    u8 pad4[4];
    f32 m8;
    f32 mC;
    f32 m10;
} Track;

f32 func_0028F05C(Curve *c, f32 t, void *keys);

void func_0028F224(Track *tr, f32 *outA, f32 *outB)
{
    f32 t = tr->m10 / (tr->m0->m20 * tr->m8);

    *outA = tr->mC * func_0028F05C(tr->m0, t, tr->m0->m24);
    *outB = tr->mC * func_0028F05C(tr->m0, t, tr->m0->m30);
}
