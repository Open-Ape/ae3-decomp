#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction. */
/* matching device: -fno-sched-interblock keeps the clamp in the fraction update. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* The two positions and the fraction are inferred from the distance calculation. */
struct Path {
    f32 fraction;
    u8 pad4[12];
    Vec start;
    Vec end;
};
struct Self {
    u8 pad0[0x20];
    void *body;
    u8 pad24[0x38 - 0x24];
    Path *path;
};

extern "C" {
Vec func_00345180(void *);
f32 func_004748AC(Vec, Vec);
extern f32 D_00635488;
}

static inline f32 GetZ(Vec v)
{
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0);
    f32 z;
    /* matching device: read the low word of the upper half. */
    __asm__("sll %0,%1,0" : "=r"(z) : "r"(high));
    return z;
}

extern "C" s32 func_005AE524(Self *self, f32 scale)
{
    s32 done = 0;
    f32 speed = GetZ(func_00345180(self->body));
    if (speed != 0.0f) {
        Path *path = self->path;
        Vec start = path->start;
        /* matching device: finish reading the start vector before loading the end. */
        __asm__("" : "+j"(start) : : "memory");
        Vec d = __builtin_mips5900_vsub(15, path->end, start, path->end);
        f32 length = __builtin_sqrtf(func_004748AC(d, d));
        f32 upper = 1.0f;
        if (length > 0.0f) {
            Path *current = self->path;
            f32 fraction = current->fraction - speed * (scale * D_00635488 / length);
            if (fraction < 0.0f) {
                fraction = 0.0f;
                done = 1;
            } else if (fraction > upper) {
                fraction = upper;
                done = 1;
            }
            current->fraction = fraction;
        }
    }
    return done;
}
