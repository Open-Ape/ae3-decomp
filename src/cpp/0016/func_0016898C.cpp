#include "common.h"

struct Obj_0016898C {
    u8 pad0[0x84];
    f32 unk84;
    f32 unk88;
};

extern "C" f32 D_0063D750;
extern "C" f32 D_0063D754;
extern "C" f32 D_0063D758;
extern "C" f32 D_0063D75C;
extern "C" f32 D_00635488;
extern "C" f32 D_006E0328;
extern "C" int func_0020BA94(void);
extern "C" f32 func_001687DC(f32);

extern "C" void func_0016898C(void)
{
    Obj_0016898C *o;
    f32 t;
    f32 r;

    if (D_0063D750 != 0.0f) {
        o = (Obj_0016898C *)func_0020BA94();
        if (o != 0) {
            /* matching device: stage the divisor beside the countdown subtraction. */
            t = D_0063D750;
            t -= D_00635488;
            asm("" : "+f"(t) : "f"(D_0063D754));
            t = t >? 0.0f;
            D_0063D750 = t;
            r = func_001687DC(t / D_0063D754);
            o->unk88 = r * D_0063D75C;
            o->unk84 = D_006E0328 + D_0063D758 * r;
        }
    }
}
