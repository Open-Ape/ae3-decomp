/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* matching device: low word of a packed vector. */
template<class T> static inline f32 LowWord(T v)
{
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 GetX(s128 v) { return LowWord(v); }
static inline f32 GetY(s128 v) { return LowWord(m2c_ee_prot3w(v)); }
static inline f32 GetZ(s128 v) { return LowWord(m2c_ee_pcpyud(v, (s128)0)); }

/* matching device: interleave a scalar with the low pair of a vector. */
static inline s128 Interleave(f32 a, s128 v)
{
    s128 result;
    asm("pextlw %0,%1,%2" : "=r"(result) : "r"(a), "r"(v));
    return result;
}

static inline s128 WithX(s128 v, f32 x)
{
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(Interleave(x, v)));
}

static inline s128 WithY(s128 v, f32 y)
{
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), Interleave(y, v));
}

static inline Vec Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec Normalized(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Inferred from the direction updates. */
struct Body {
    u8 pad[0x50];
    Vec velocity;
    u8 pad60[0x10];
    Vec direction;
};

struct Steering {
    void *vt;
    Body *body;
    s32 mode;
    f32 duration;
    Vec heading;
    Vec up;
    f32 along;
    f32 lift;
};

extern "C" void func_0017F9C8(Steering *self, const s128 *target, f32 duration)
{
    self->duration = duration;
    self->heading = Normalized((Vec)WithY(*target, 0.0f));
    f32 x = GetX(*target);
    f32 z = GetZ(*target);
    f32 length = __builtin_sqrtf(x * x + z * z);
    Vec rise = (Vec)m2c_ee_vec4_bits(0.0f, GetY(*target), length, 1.0f);
    self->up = Normalized(Cross(rise, (Vec)WithX((s128)0, 1.0f)));
    Body *body = self->body;
    Vec along = Dot(body->velocity, self->heading);
    Vec lift = Dot(body->direction, self->up);
    self->lift = LowWord(lift);
    self->along = LowWord(along);
}
