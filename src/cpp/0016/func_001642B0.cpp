#include "common.h"

// Curve as in src/cpp/0016/func_00163C9C.cpp
struct Curve {
    f32 (*fn)(f32);
    u8 revT;
    u8 revV;
    f32 Eval(f32 t, f32 base, f32 scale)
    {
        if (revT)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 vv;
        if (revV)
            vv = 1.0f - v;
        else
            vv = v;
        return base + scale * vv;
    }
};

struct Obj_001642B0 {
    u8 pad0[0xB8];
    f32 speed;
    u8 padBC[4];
    f32 time;
    u8 padC4[0x110 - 0xC4];
    f32 base;
    f32 scale;
    Curve *curve;
};

extern "C" f32 D_0063D55C;
extern "C" f32 func_00163C88(Obj_001642B0 *self);

extern "C" f32 func_001642B0(Obj_001642B0 *self)
{
    f32 d = func_00163C88(self);
    f32 u = self->time / d <? 1.0f;
    f32 k = D_0063D55C * self->speed;
    return k * self->curve->Eval(u, self->base, self->scale);
}
