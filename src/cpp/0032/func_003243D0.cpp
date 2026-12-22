#include "common.h"

/* Layouts and names are inferred from the field accesses. */
struct Actor {
    u8 pad0[0x840];
    s32 mode;
};

struct Action {
    u8 pad0[4];
    Actor *actor;
    u8 pad8[0x24];
    s32 ticks;
};

extern "C" {
extern f32 D_00635484, D_00635488;
extern f32 D_00649924;
void func_00324044(Action *, f32);
}

/* matching device: this truncation stays in the FPU; a cast goes through a general register. */
static inline f32 Trunc(f32 x)
{
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "=f"(x) : "0"(x));
    return x;
}

/* Every `frames` frames, moves the gauge up by one step, stopping at each multiple of 100 on the way. */
extern "C" void func_003243D0(Action *self, s32 frames)
{
    f32 step = 10.0f;
    if (self->actor->mode != 1)
        step = 5.0f;
    if (--self->ticks == 0) {
        self->ticks = (s32)(((f32)frames + 0.499999f) * D_00635484 * 0.016666666f);
        f32 total = D_00649924;
        step *= D_00635488;
        f32 before = (f32)(s32)(total * 0.01f);
        f32 after = Trunc((total + step) * 0.01f);
        if (before != after)
            step = after * 100.0f - total;
        func_00324044(self, step);
    }
}
