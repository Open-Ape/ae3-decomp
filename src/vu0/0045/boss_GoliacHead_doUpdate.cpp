#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
extern "C" f32 func_0044BD5C(u128, s32);
extern "C" u128 func_0044BD80(u128, s32, f32);

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(const ElemRef &from) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline void ElemRef::operator=(const ElemRef &from) const
{
    f32 value = func_0044BD5C(from.p->q, from.i);
    p->q = func_0044BD80(p->q, i, value);
}

/* matching device: -mvu0-use-vf1-vf31 enables the vector length and reciprocal square root. */
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant one for vrsqrt. */
register Vec unit asm("vf0");

static inline f32 X(Vec v)
{
    f32 x;
    /* matching device: copy the low word into a scalar before the square root. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

static inline Vec LengthSquared(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline f32 Length(u128 v) { return __builtin_sqrtf(X(LengthSquared((Vec)v))); }

static inline u128 Normalize(u128 a)
{
    Vec v = (Vec)a;
    Vec d = LengthSquared(v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return (u128)__builtin_mips5900_vmulf(15, v, inv, v);
}

static inline u128 SetY(u128 v, f32 y)
{
    v2di xy;
    /* matching device: insert a scalar in the second word without disturbing z and w. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    v2di zw = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)m2c_ee_ppacw(zw, xy);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline f32 Alpha(s128 color)
{
    s128 w = m2c_ee_prot3w(m2c_ee_pcpyud(color, (__int128_t)0));
    f32 result;
    /* matching device: extract the low word of the rotated pair. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(w));
    return result;
}

static inline s128 Opaque(s128 color)
{
    s128 z = m2c_ee_ppacw_bits(1.0f, color);
    return m2c_ee_pcpyld(m2c_ee_prot3w(z), color);
}

/* Inferred from the two child updates, smoothed vectors and color track. */
struct Track {
    u8 gap[0x10];
    s128 color;
    void *data;
};
struct boss_GoliacHead {
    u8 gap[0x58];
    s32 state;
    u8 gap5C[0x84];
    void *model;
    u128 position, direction;
    u8 gap110[0x10];
    f32 dt;
    u8 gap124[8];
    f32 value;
    u128 base;
    Vec4 target;
    u8 gap150[0x20];
    f32 remaining;
    u8 control[0x40];
    u8 active, gap1B5, flag, gap1B7;
    boss_GoliacHead *left, *right;
    u8 gap1C0[12];
    void *first, *second;
    u8 gap1D4[0xCCC];
    Track track;
};

extern "C" {
void func_001043E8(boss_GoliacHead *, s32, u8);
f32 func_001065E0(f32, f32, f32);
u128 func_00108830();
void func_0010A86C(void *);
void func_0010E974(void *);
void *func_0010F894(void *);
void func_002464D0(Track *);
void func_0026AF28(void *, s128);
void func_0026AF54(void *, f32);
void func_0026AF80(void *, s32);
void func_00455B6C(boss_GoliacHead *);
void func_00455DCC(boss_GoliacHead *);
void func_0045608C(boss_GoliacHead *);

void boss_GoliacHead_doUpdate(boss_GoliacHead *p)
{
    if (p->second)
        func_0010E974(p->second);
    if (p->first)
        func_0010E974(p->first);
    switch (p->state) {
    case 0: break;
    case 1: func_00455B6C(p); break;
    case 2: func_00455DCC(p); break;
    case 3: func_0045608C(p); break;
    case 4: break;
    case 5:
        if (p->left->state == 2 && p->right->state == 2)
            func_001043E8(p, 6, 1);
        break;
    case 6: break;
    }
    if (p->remaining > 0.0f) {
        p->remaining -= p->dt;
        if (p->remaining <= 0.0f) {
            p->remaining = 0.0f;
            if (p->state == 5)
                func_001043E8(p, 3, 1);
        }
    }
    func_0010A86C(p->control);

    p->base = Add(Scale(p->base, 0.8f),
        Scale(Add(Add(p->position, Scale(p->direction, 50.0f)), Pack(0.0f, 55.0f, 0.0f, 0.0f)), 0.2f));

    Vec4 point;
    point.q = Add(func_00108830(), Pack(0.0f, 10.0f, 0.0f, 0.0f));
    u128 flat = SetY(func_00108830(), 0.0f);
    f32 radius = 60.0f;
    if (Length(flat) < radius) {
        Vec4 old = point;
        point.q = Scale(Normalize(SetY(point.q, 0.0f)), radius);
        point[1] = old[1];
    }

    u128 prev = p->target.q;
    f32 len = Length(Sub(SetY(point.q, 0.0f), SetY(p->base, 0.0f)));
    p->target.q = Add(p->base, Scale(p->direction, len));
    p->target[1] = point[1];
    p->target.q = Add(Scale(prev, 0.8f), Scale(p->target.q, 0.2f));

    f32 value = 15.0f - func_001065E0(Length(Sub(SetY(func_00108830(), 0.0f), p->base)), 50.0f, 200.0f) * 10.0f;
    if (!p->flag)
        value += 20.0f;
    p->value += (value - p->value) * p->dt;
    p->active = 1;

    func_002464D0(&p->track);
    bool active = p->track.data != 0;
    s128 color = p->track.color;
    if (active && func_0010F894(p->model)) {
        func_0026AF80(func_0010F894(p->model), active);
        func_0026AF54(func_0010F894(p->model), Alpha(color));
        func_0026AF28(func_0010F894(p->model), Opaque(color));
    }
}
}
