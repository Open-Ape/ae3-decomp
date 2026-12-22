/* Tests whether a point lies in front of the actor's eye; stores the point and its distance when it does. */
/* matching device: -fno-gcse keeps the second squared length of the eye offset inside the hit branch. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w supplies the numerator for vrsqrt. */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return d;
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Layout and names inferred from the accesses below. */
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x520 - 0xF0];
    Vec forward, up, head;
    u8 pad550[0x570 - 0x550];
    Vec look;
    u8 pad580[0x8C4 - 0x580];
    f32 targetTime, targetDistance;
    u8 pad8CC[4];
    Vec target;
};

extern "C" {
f32 func_0036DBF4(f32);

s32 func_003460EC(Actor *self, Vec point)
{
    f32 limit = func_0036DBF4(1.134463787f);
    Vec view = add(scale(self->look, 0.5f), scale(self->facing, 0.5f));
    Vec eye = add(add(self->head, scale(self->forward, 1.0f)), scale(self->up, 2.0f));
    view = normalized(view);
    Vec offset = sub(point, eye);
    s32 visible = getX(dot(normalized(offset), normalized(view))) > limit;
    if ((u8)visible) {
        self->target = point;
        self->targetTime = 0.2f;
        self->targetDistance = __builtin_sqrtf(getX(dot(offset, offset)));
        return 1;
    }
    return 0;
}
}
