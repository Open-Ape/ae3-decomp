#include "common.h"

typedef int Words __attribute__((vector_size(16)));
/* Paired offsets and increments suggest a two-axis scroll. */
typedef struct {
    u8 pad[0x20];
    s32 handle;
    f32 pos[2], speed[2], step[2];
} Scroll;

void func_0026B1E0(s32, s32, s32, s128);

static inline f32 Whole(f32 x)
{
    f32 whole;
    /* matching device: keep the truncation in the floating-point unit. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    return whole;
}

static inline Words Pair(f32 x, f32 y)
{
    Words r;
    /* matching device: pack two scalar words. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

void func_00339F08(Scroll *self)
{
    if (self->handle) {
        f32 offset[2] = { 0, 0 };
        s32 i;
        for (i = 0; i < 2; ++i) {
            /* matching device: use f0 for the increment and f1 for the accumulator. */
            register f32 speed asm("$f0") = self->speed[i];

            s32 moving = speed != 0.0f;
            if ((u8)moving) {
                f32 f = self->pos[i] + speed;

                f32 step = self->step[i];
                f -= Whole(f);
                self->pos[i] = f;
                f = step != 0.0f ? f - Whole(f / step) * step : 0.0f;
                offset[i] = self->pos[i] - f;
            }
        }
        Words xy = Pair(offset[0], offset[1]);
        Words zw = Pair(0.0f, 0.0f);
        func_0026B1E0(self->handle, (s32)self, 0, (s128)__builtin_mips5900_ppacw(zw, xy));
    }
}
