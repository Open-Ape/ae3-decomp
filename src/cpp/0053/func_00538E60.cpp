#include "common.h"

typedef struct { s128 a, b; } Key;
typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: ppacw lane packing */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    s32 items[7];
    s32 v1C;
    u8 pad20[4];
    s32 v24;
    bool busy;
    bool back;
    u8 pad2A[2];
    s32 cur;
    s32 state[7];
} Self;

extern "C" {
s32 func_0038AA78(void *, s32);
void func_00362178(Key *);
void func_0029D914(s32, s32, v4si, f32);
s32 func_0053A818(Self *, s32, s32);
extern char D_00699D38[];
extern Key D_006F3E90;
extern Key D_006F3EB0;
}

extern "C" void func_00538E60(Self *self)
{
    char *pad;
    Key k;
    if (self->state[0] != 2 && self->state[1] != 2 && self->state[2] != 2 && self->state[3] != 2 &&
        self->state[4] != 2 && self->state[5] != 2 && self->state[6] != 2)
        return;
    bool on = 1;
    func_0029D914(self->items[self->cur], 0, Vec4(-0.03f, 0.03f, 0.0f, 0.0f), 0.08f);
    pad = D_00699D38;
    if ((func_0038AA78(pad, 4) == 1 | func_0038AA78(pad, 4) == 4) & !self->busy) {
        k = D_006F3E90;
        s32 n;
        func_00362178(&k);
        self->v1C = func_0053A818(self, self->cur, 1);
        n = self->cur + func_0053A818(self, self->cur, 1);
        self->cur = n;
        if (n >= 7)
            self->cur = n - 7;
        self->busy = on;
        self->v24 = 9;
        self->back = 0;
    } else if ((func_0038AA78(pad, 4) == 2 | func_0038AA78(pad, 4) == 3) & !self->busy) {
        k = D_006F3EB0;
        s32 n;
        func_00362178(&k);
        self->v1C = func_0053A818(self, self->cur, 0);
        n = self->cur - func_0053A818(self, self->cur, 0);
        self->cur = n;
        if (n < 0)
            self->cur = n + 7;
        self->busy = on;
        self->v24 = 9;
        self->back = on;
    }
}
