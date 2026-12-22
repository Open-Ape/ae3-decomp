/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

/* Field names inferred from the hit response. */
struct Hit {
    u8 pad[0x10];
    s128 position;
};
struct Target {
    u8 pad[0x30];
    Vec position;
};
struct Self {
    u8 pad[0x30];
    Vec position;
    u8 pad40[0xAC];
    void *source;
    u8 padF0[0x78];
    bool active;
    u8 pad169[0x337];
    s128 point, axis;
    u8 pad4C0[0x10];
    Vec push;
    u8 pad4E0[4];
    f32 speed;
    u8 pad4E8[0xC];
    f32 power;
    u8 pad4F8[0x24];
    f32 delay;
    u8 pad520[0x20];
    Vec home;
};

extern "C" {
extern s32 D_0064991C;
extern f32 D_006999E4;
s32 func_0037A890(Target *);
s32 func_002216C0(Target *);
Vec func_0037A948();
f32 func_004748AC(Vec, Vec);
Vec func_0037E7F4(void *);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return r;
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* matching device: one operand for both lanes lowers the use count of the constant, which keeps it in s1. */
static inline s128 pair(f32 v)
{
    s128 result;
    /* matching device: a single operand for both lanes steers register allocation. */
    __asm__("ppacw %0,%1,%1" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 distance(Vec a, Vec b)
{
    Vec d = sub(a, b);
    return __builtin_sqrtf(func_004748AC(d, d));
}

static inline bool playerNear(const Self *self)
{
    return distance(func_0037A948(), self->home) < D_006999E4;
}

extern "C" s32 func_005EFA74(Self *self, Target *target, s32, const Hit *hit)
{
    if (self->delay < 0.3f)
        return 0;
    /* matching device: 64-bit flags keep the masked test of the distance result. */
    s64 near = false;
    s32 struck = func_0037A890(target);
    if (func_002216C0(target) && (D_0064991C == 2 || D_0064991C == 6)) {
        s64 x = playerNear(self);
        if (x)
            near = true;
    }
    if (!struck && !near)
        return 2;
    s128 point = hit->position;
    self->point = point;
    Vec axis = normalize(cross(normalize(sub((Vec)point, target->position)), normalize(sub((Vec)point, self->position))));
    self->power = 1.0f;
    self->active = true;
    self->axis = setW((s128)axis, 1.0f);
    if (D_0064991C == 1)
        self->power = 2.0f;
    Vec direction = normalize(sub(func_0037E7F4(self->source), target->position));
    s128 xy = m2c_ee_ppacw_bits(1.5f, 1.0f);
    s128 scale = m2c_ee_ppacw(pair(1.0f), xy);
    self->speed += self->power * 1.6f;
    self->push = __builtin_mips5900_vmul(15, direction, (Vec)scale, direction);
    return 1;
}
