#include "common.h"

/* The two thresholds produce held bits and a mask of newly set bits. */
typedef struct {
    u8 pad[0x680];
    s128 v0, v1, v2, v3;
    u8 pad6C0[0x14];
    f32 x, y;
    s32 a, b, pressed, held;
    s32 pad6EC;
    s16 timer;
    s16 pad6F2;
    s32 flags;
} State;

typedef struct {
    u8 pad[0x20];
    s128 a;
    u8 pad30[0x10];
    s128 b;
    u8 pad50[0x10];
    f32 value;
    u8 pad64[0xC];
} Reading;
extern Reading D_00649730[];
extern s32 D_006496F8[];

void func_002E4D14(State *s)
{
    Reading *in = D_00649730;
    s32 *id = D_006496F8;
    s32 bits = 0;

    if ((s->flags & 0x2000000) || s->timer > 0) {
        s->x = 0;
        s->v0 = 0;
        s->y = 0;
        s->v1 = 0;
        s->a = 0;
        s->v2 = 0;
        s->b = 0;
        s->v3 = 0;
        s->pressed = 0;
        s->held = 0;
        return;
    }

    s->v0 = in[0].b;
    s->a = id[1];
    s->v1 = in[0].a;
    /* matching device: keep the first reading in f0 through both comparisons. */
    register f32 x asm("$f0") = in[0].value;
    s->x = x;
    s->v2 = in[1].b;
    s->v3 = in[1].a;
    s->y = in[1].value;
    s->b = id[0];

    if (x >= 1.0f)
        bits = 1;
    if (s->y >= 1.0f)
        bits |= 2;
    s->pressed = (bits ^ s->held) & bits;
    s->held = bits;
    if (s->x > 1.0f)
        s->x = 1.0f;
    if (s->y > 1.0f)
        s->y = 1.0f;
}
