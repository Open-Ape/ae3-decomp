#include "common.h"

/* Camera fields inferred from the copied value at 0x190 and the reset block at 0x204. */
typedef struct {
    u8 pad0[0x180];
    s32 f180;
    s32 f184;
    u8 pad188[8];
    f32 f190;
    f32 f194;
    f32 f198;
    u8 pad19C[0x68];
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

void func_005832F0(void *self, Cam *c)
{
    /* matching device: retain the base in f2 while f3 holds the damping constant. */
    register f32 base asm("$f2") = c->f190;
    f32 rate = 0.1f;

    c->f180 = 0;
    c->f224 = rate;
    c->flags &= ~0xC0;
    c->f208 = rate;
    c->f20C = 0.05f;
    c->f198 = base;
    c->f218 = 0.05f;
    c->f214 = rate;
    c->f194 = base;
    c->f184 = 0;
    c->f204 = 18.0f;
    c->f210 = 24.0f;
    c->f220 = 50.0f;
}
