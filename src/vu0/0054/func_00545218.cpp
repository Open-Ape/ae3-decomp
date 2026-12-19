// func_00545218: casts a ray five units straight down from the position at +0x60. With no hit the value at +0x80
// becomes -1; with a hit and the flag at +0x84 set, D_00635488 is taken off it.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Hit {
    u8 pad0[0x2C];
    bool hit;
    u8 pad2D[3];
} __attribute__((aligned(16)));
struct X {
    u8 pad0[0x60];
    Vec pos;
    u8 pad70[0x10];
    f32 f80;
    u8 b84;
};
extern f32 D_00635488;
extern "C" void func_0028FFB0(Hit *, s128, s128, s32, f32, s32, s32);
extern "C" void func_00545218(X *self)
{
    Hit hit;
    /* matching device: build the unit up vector from vf0. */
    register Vec unit asm("vf0");
    Vec start = self->pos;
    Vec offset;
    offset = __builtin_mips5900_vsub(13, unit, unit, offset);
    offset = __builtin_mips5900_vaddbc(2, unit, unit, 8, offset);
    offset = __builtin_mips5900_vmulf(15, offset, 5.0f, offset);
    Vec end = __builtin_mips5900_vsub(15, start, offset, start);
    func_0028FFB0(&hit, (s128)start, (s128)end, 0, 0.0f, 0, 0);
    if (!hit.hit)
        self->f80 = -1.0f;
    else if ((bool)!(self->b84 & 1))
        return;
    else
        self->f80 -= D_00635488;
}
