#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* Field names reflect how each value is used here. */
typedef struct {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x39C];
    s32 flags;
} Actor;
typedef struct {
    void *owner;
    Actor *actor;
} State;
typedef struct {
    Vec normal;
    u8 pad10[0x10];
    f32 amount;
} Hit;

/* matching device: vf0 supplies zero and one. */
register Vec unit asm("vf0");
f32 func_00328CF0(void *);
s32 func_0020BA94(void);
s32 func_0032176C(void);
s32 func_00328D10(State *);

static inline Vec Dot(Vec v, Vec b)
{
    v = __builtin_mips5900_vmul(15, v, b, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

/* matching device: use the low word of a vector as a float. */
static inline f32 Low(Vec v)
{
    f32 k;
    asm("sll %0,%1,0" : "=r"(k) : "r"(v));
    return k;
}

/* matching device: clear only the Y component. */
static inline Vec Flat(Vec v)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

/* Returns 1 when a hit should be accepted: the actor faces against the hit normal within the allowed angle. */
s32 func_00328D6C(State *self, void *arg1, Hit *hit, u8 force)
{
    Actor *actor = self->actor;
    if (hit->amount <= 0.0f) return 0;
    {
        Vec n = hit->normal;
        if (__builtin_sqrtf(Low(Dot(n, n))) > 0.0f) {
            /* matching device: one scratch vector for zero, squared length and unit direction. */
            Vec facing = actor->facing;
            Vec t = __builtin_mips5900_vsub(15, unit, unit, unit);
            Vec dir = __builtin_mips5900_vsub(15, t, n, t);
            f32 inv, k;
            dir = Flat(dir);
            t = __builtin_mips5900_vmul(15, dir, dir, dir);
            t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
            t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
            inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, t, 1));
            t = __builtin_mips5900_vmulf(15, dir, inv, dir);
            k = Low(Dot(facing, t));
            if (k < func_00328CF0(arg1)) return 0;
        }
    }
    if (force) return 1;
#ifndef VERSION_SCPS_15096
    if (func_0020BA94() == func_0032176C()) return 1;
#endif
    if (actor->flags & 0x1000) return 0;
    return func_00328D10(self);
}
