/* matching device: enable VU0 for the dot product and reflection. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* Field names reflect the count limit and the reflected direction passed to the owner. */
typedef struct {
    u8 pad[0x30];
    Vec pos;
    u8 pad40[0x40];
    void *owner;
    s16 limit, count;
} State;

/* matching device: vf0 supplies zero and one. */
register Vec unit asm("vf0");
void BulletEntity_hro_laser_create(void *, s32, s128, s128, s32, s32);
void Entity_kill(void *);

static inline Vec Dot(Vec v, Vec b)
{
    Vec sq = __builtin_mips5900_vmul(15, v, b, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    return __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
}

s32 func_0032744C(State *self, s128 dir, s128 normal, u8 force)
{
    Vec v = (Vec)dir;
    s32 ok = 0;
    if (self->count < self->limit) {
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        Vec neg = __builtin_mips5900_vsub(15, zero, v, zero);
        Vec dot = Dot(neg, (Vec)normal);
        f32 k;
        /* matching device: use the low word of the dot product. */
        asm("sll %0,%1,0" : "=r"(k) : "r"(dot));
        if (force || 0.0f < k) {
            s128 lo;
            /* matching device: clear only the Y component of the normal. */
            asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(normal));
            Vec flat = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(normal, normal), lo);
            Vec delta = __builtin_mips5900_vmulf(15, flat, k, flat);
            delta = __builtin_mips5900_vmulf(15, delta, 2.0f, delta);
            Vec bounce = __builtin_mips5900_vadd(15, v, delta, delta);
            f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Dot(bounce, bounce), 1));
            Vec direction = __builtin_mips5900_vmulf(15, bounce, inv, bounce);
            Vec start = __builtin_mips5900_vsub(15, self->pos, v, self->pos);
            ++self->count;
            BulletEntity_hro_laser_create(self->owner, 0, (s128)start, (s128)direction, self->limit, self->count);
            ok = 1;
        }
    }
    Entity_kill(self);
    return ok;
}
