#include "common.h"

/* Stores a quad as its first corner plus three deltas, then derives two texture spans from the wider horizontal
   edge: one at the fixed 512 scale, one at the current scale. */
struct Quad {
    u8 pad0[0x10];
    f32 x0, y0;
    f32 dx1, dy1, dx2, dy2, dx3, dy3;
    u8 pad30[0x30];
    s16 fixedSpan, scaledSpan;
};

extern "C" {
extern s32 D_00649DC4;
void func_00288A10(Quad *, f32, f32, f32, f32, f32, f32, f32, f32);
}

static inline f32 Abs(f32 x)
{
    f32 o;
    /* matching device: abs.s as an asm statement; the builtin is scheduled earlier and frees a delay slot. */
    __asm__("abs.s %0,%1" : "=f"(o) : "f"(x));
    return o;
}

void func_00288A10(Quad *self, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3)
{
    f32 fixed = 512.0f;
    f32 scale = D_00649DC4;
    self->x0 = x0;
    self->y0 = y0;
    self->dx1 = x1 - x0;
    self->dy1 = y1 - y0;
    self->dy2 = y2 - y0;
    self->dy3 = y3 - y0;
    self->dx2 = x2 - x0;
    self->dx3 = x3 - x0;
    f32 left = Abs(x0) < Abs(x2) ? x0 : x2;
    f32 right = Abs(x3) < Abs(x1) ? x1 : x3;
    f32 width = right - left;
    self->fixedSpan = (s16)(fixed * width);
    self->scaledSpan = (s16)(scale * width);
}
