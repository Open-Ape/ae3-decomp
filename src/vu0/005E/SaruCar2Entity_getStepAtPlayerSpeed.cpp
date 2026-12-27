#include "common.h"
#include "game/entity/SaruCar2Entity.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

struct State {
    u8 pad0[0x80];
    Vec vector;
};

extern "C" {
extern State *D_006999C0;
Vec SaruCar2Entity_getPathPosition(SaruCar2Entity *, f32);
f32 Vector_dot(Vec, Vec);
}

/* matching device: keep the distance comparison as a bool. */
static inline bool Reached(f32 distance, f32 limit)
{
    return distance >= limit;
}

/* Search forward in steps of 0.001 until the displacement reaches the reference length. */
extern "C" f32 SaruCar2Entity_getStepAtPlayerSpeed(SaruCar2Entity *self)
{
    f32 result = 0.0f;
    Vec v = D_006999C0->vector;
    f32 length = __builtin_sqrtf(Vector_dot(v, v));
    Vec start = SaruCar2Entity_getPathPosition(self, self->pathTime);
    f32 t = self->pathTime + 0.001f;
    s32 count = 0;
    for (;;) {
        Vec point = SaruCar2Entity_getPathPosition(self, t);
        Vec d = __builtin_mips5900_vsub(15, point, start, point);
        if (Reached(__builtin_sqrtf(Vector_dot(d, d)), length)) {
            result = t - self->pathTime;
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
