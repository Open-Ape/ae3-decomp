/* matching device: -mvu0-use-vf1-vf31 computes the squared distance in VU0.
   -fno-strict-aliasing keeps the state reset after the return address reload. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the two position stores and the paired range calls. */
struct Range {
    f32 distance, speed, accel, first, last;
};
struct Motion {
    Vec from, to;
    u8 pad20[0x20];
    Range travel, lift;
    u8 pad68[0xC];
    f32 height;
    s32 state;
    f32 middle;
};

extern "C" void SpeedCurve_set(Range *, f32, f32, f32);
extern "C" f32 game_pictureRate;

static inline f32 Length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

extern "C" void enemyAttack_setTravelAndLiftCurves(Motion *self, const Vec *from, const Vec *to,
                              f32 h, f32 speed, f32 accel)
{
    self->from = *from;
    self->to = *to;
    /* matching device: issue the height store before saving the speed register. */
    asm("swc1 %1,%0" : "=m"(self->height) : "f"(h));
    /* matching device: share the saved register between distance and scale. */
    register f32 distance asm("$f20") = Length(__builtin_mips5900_vsub(15, self->to, self->from, self->to));
    SpeedCurve_set(&self->travel, distance, speed, accel);
    f32 ratio = h / distance;
    ratio += ratio;
    SpeedCurve_set(&self->lift, h, speed * ratio, accel * ratio);
    self->middle = game_pictureRate * (self->travel.first + self->travel.last);
    self->state = 0;
}
