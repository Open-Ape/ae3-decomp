#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

struct Self {
    u8 pad0[0x1AC];
    f32 t;
};

struct State {
    u8 pad0[0x80];
    Vec vector;
};

extern "C" {
extern State *D_006999C0;
Vec func_005EB1C8(Self *, f32);
f32 func_004748AC(Vec, Vec);
}

/* matching device: keep the distance comparison as a bool. */
static inline bool Reached(f32 distance, f32 limit)
{
    return distance >= limit;
}

/* Search forward in steps of 0.001 until the displacement reaches the reference length. */
extern "C" f32 func_005ED464(Self *self)
{
    f32 result = 0.0f;
    Vec v = D_006999C0->vector;
    f32 length = __builtin_sqrtf(func_004748AC(v, v));
    Vec start = func_005EB1C8(self, self->t);
    f32 t = self->t + 0.001f;
    s32 count = 0;
    for (;;) {
        Vec point = func_005EB1C8(self, t);
        Vec d = __builtin_mips5900_vsub(15, point, start, point);
        if (Reached(__builtin_sqrtf(func_004748AC(d, d)), length)) {
            result = t - self->t;
            break;
        }
        if (count >= 256) {
            break;
        }
        ++count;
        t += 0.001f;
    }
    return result;
}
