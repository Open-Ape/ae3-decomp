#include "common.h"

extern "C" {
f32 func_0044BD5C(u128, s32);
u128 func_0044BD80(u128, s32, f32);
}
struct Lane {
    u128 *vec;
    s32 axis;

    Lane() {}
    operator f32() const { return func_0044BD5C(*vec, axis); }
    void set(f32 f) { u128 *p = vec; *p = func_0044BD80(*p, axis, f); }
};
struct Source { u8 pad[0x30]; u128 value; };
struct Destination { u8 pad[0x60]; u128 value; };

extern "C" void func_0051F810(Destination *out, Source *in)
{
    Lane dx, sx, dy, sy, dz, sz;
    dx.vec = &out->value;
    sx.vec = &in->value;
    dx.axis = 0;
    sx.axis = 0;
    dx.set(sx);
    dy.axis = 1;
    sy.axis = 1;
    dy.vec = &out->value;
    sy.vec = &in->value;
    dy.set(sy);
    dz.vec = &out->value;
    sz.vec = &in->value;
    dz.axis = 2;
    sz.axis = 2;
    dz.set(sz);
}
