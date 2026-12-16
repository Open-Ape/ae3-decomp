#include "common.h"

typedef struct {
    s32 pad[3];
    f32 fC;
    f32 f10;
    s32 f14;
} Obj28F;

extern Obj28F *D_00691FC8;
Obj28F *func_0041B800(u32 n);
void func_00522A04(Obj28F *o, void *tmp);
void func_005229FC(void *tmp);

void func_0028FAF4(void *self, s32 c, f32 a, f32 b)
{
    u8 sp[0x10];
    Obj28F *o;

    if (D_00691FC8 == 0) {
        o = func_0041B800(0x18);
        func_00522A04(o, sp);
        func_005229FC(sp);
        D_00691FC8 = o;
        o->fC = 0;
        /* matching device: preserve the neighboring load and store order. */
        while (0) {}
        o->f10 = 0;
        o->f14 = 0;
    }
    D_00691FC8->f10 = b;
    D_00691FC8->f14 = c;
    D_00691FC8->fC = a;
}
