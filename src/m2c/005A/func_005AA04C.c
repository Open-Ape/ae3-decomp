#include "common.h"

extern f32 D_00635488;

typedef struct {
    u8 pad0[0x204];
    f32 f204;
    f32 f208;
    f32 f20C;
    f32 f210;
    f32 f214;
    f32 f218;
    s32 flags;
    f32 f220;
    f32 f224;
} Cam;

void func_005AA04C(void *self, Cam *c)
{
    f32 zero = 0.0f;
    c->f208 = zero;
    c->f214 = zero;
    c->flags &= ~0x40;
    c->f224 = D_00635488 * 20.0f;
    c->f220 = 60.0f;
    c->f204 = -10.0f;
    c->f210 = 48.0f;
    c->f20C = 0.1f;
    c->f218 = 0.2f;
}
