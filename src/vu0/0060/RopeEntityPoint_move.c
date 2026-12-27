/* Field names are inferred from access offsets and use. */
/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction order and register allocation. */
#include "m2c_ee_packed.h"

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: extract the low word without converting the bits. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

typedef float Vec __attribute__((vector_size(16)));
typedef struct {
    u8 *owner;
    u8 pad[12];
    s128 position;
    s128 velocity;
} Object;

extern f32 Vector_dot(Vec, Vec);
extern s128 simd_Vector_make(f32, f32, f32, f32);
extern s128 simd_withW(s128, f32);

static inline s128 set_y(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace Y with the low word of the float. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

void RopeEntityPoint_move(Object *self)
{
    Vec v = (Vec)self->velocity;
    f32 speed = __builtin_sqrtf(Vector_dot(v, v));
    if (speed > 10.0f) {
        f32 scale = 10.0f / speed;
        Vec old = (Vec)self->velocity;
        Vec multiplier = (Vec)simd_Vector_make(scale, scale, scale, 1.0f);
        Vec capped = __builtin_mips5900_vmul(15, old, multiplier, old);
        self->velocity = (s128)capped;
        self->velocity = simd_withW(self->velocity, 1.0f);
    }
    s128 velocity = self->velocity;
    Vec p = (Vec)self->position;
    u8 enabled = self->owner[0x177];
    Vec next = __builtin_mips5900_vadd(15, p, (Vec)velocity, p);
    s128 bits = (s128)next;

    self->position = bits;
    if (enabled && low(m2c_ee_prot3w(bits)) < 0.0f) {
        self->position = set_y(bits, 0.0f);
        self->velocity = set_y(velocity, -low(m2c_ee_prot3w(velocity)));
    }
}
