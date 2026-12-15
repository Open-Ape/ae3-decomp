#include "common.h"

typedef struct { s128 a, b; } Key;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 p4;
    void *p8;
    s32 pC;
    s32 sel;
    s32 f14;
} Self;

s32 func_0038AA78(void *, s32);
void func_00362178(Key *);
void func_005310D8(Self *, s32);
u128 func_002B508C(void *, s32, s32);
f32 func_0044C3A8(u128);
void func_0038C44C(s32, f32, f32, f32);
extern char D_00699D38[];
extern Key D_006F2230;
extern s32 D_006B0178[];

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: x lane as a single instruction */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

void func_00531284(Self *self)
{
    char *pad = D_00699D38;
    s32 old = self->sel;
    if (func_0038AA78(pad, 0) == 3) {
        s32 t = self->sel - 1;
        if (t >= 0)
            self->sel = t;
        if (!self->b1 && self->sel == 0)
            self->sel = 1;
        if (!self->b2 && self->sel == 1)
            self->sel = 0;
    } else if (func_0038AA78(pad, 0) == 4) {
        s32 t = self->sel + 1;
        if (t < 3)
            self->sel = t;
        if (!self->b2 && self->sel == 1)
            self->sel = 2;
        if (!self->b3 && self->sel == 2)
            self->sel = 1;
    }
    if (old != self->sel) {
        Key k = D_006F2230;
        func_00362178(&k);
        self->f14 = 0;
        func_005310D8(self, 1);
    }
    {
        u128 v = func_002B508C(self->p8, D_006B0178[self->sel], 4);
        f32 y = func_0044C3A8(v);
        func_0038C44C(self->p4, GetX(v), y, 0.2f);
    }
}
