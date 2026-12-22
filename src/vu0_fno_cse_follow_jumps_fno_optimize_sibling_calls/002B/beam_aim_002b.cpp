#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector math, and -fno-cse-follow-jumps reads the Z lane again for the
 * upper limit. The other option of this folder makes no difference here. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 r[4];
    Matrix() { func_00441F40(this); }
};
struct Name { s128 lo, hi; };

/* Layouts inferred from the matrix lookup, the position stores and the angle limits. */
struct Owner {
    u8 pad[0x210];
    s128 position, direction;
    u8 pad230[0x460];
    s128 input;
    u8 pad6A0[0x34];
    f32 rate;
    u8 pad6D8[0x16];
    s16 delay;
    u8 pad6F0[4];
    s32 flags;
#ifdef VERSION_SCPS_15096
    u8 pad6F8[0x60];
#else
    u8 pad6F8[0x68];
#endif
    void *model;
};
struct Target {
    u8 pad[0x20];
    s128 base, end;
    u8 pad40[0x10];
    s128 angles;
};

extern "C" {
extern const Name D_006F8F20, D_006F8F40;
extern const char D_006F8F60[];
Target *func_002BD32C(s32);
void *func_00268AA4(void *);
s32 func_002564AC(void *, const Name &, Matrix *);
s32 func_00277D0C(Owner *, const Name &, Matrix *);
void *func_002716BC();
Name func_0035AB88(const char *);
s32 func_003713F8(void *, const Name &);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(s128);
f32 func_0044C3A8(s128);
f32 func_0044C3B8(s128);
s128 func_0044C3C8(s128, f32);
s128 func_0044C3DC(s128, s128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline s128 add(s128 a, s128 b)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vadd(15, v, (Vec)b, v);
}

static inline s128 sub(s128 a, s128 b)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vsub(15, v, (Vec)b, v);
}

static inline s128 scale(s128 a, f32 s)
{
    Vec v = (Vec)a;
    return (s128)__builtin_mips5900_vmulf(15, v, s, v);
}

static inline s128 cross(s128 p, s128 q)
{
    Vec a = (Vec)p, b = (Vec)q;
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v = __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
    return (s128)v;
}

static inline s128 normalize(s128 q)
{
    Vec v = (Vec)q;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return (s128)d;
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

static inline s128 pair(s128 v, f32 y)
{
    s128 q;
    /* matching device: place a scalar beside the low word. */
    asm("pextlw %0,%1,%2" : "=r"(q) : "r"(y), "r"(v));
    return q;
}
static inline s128 setX(s128 v, f32 x) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(pair(v, x))); }
static inline s128 setY(s128 v, f32 y) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), pair(v, y)); }
static inline s128 setZ(s128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(pair(m2c_ee_pcpyud(v, v), z)), v); }

static inline bool less(f32 a, f32 b) { return a < b; }

static inline s128 axisQuat(s128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    return func_0044C3C8(scale(axis, s), func_0036DBF4(half));
}

static inline s128 eulerQuat(s128 a)
{
    s128 qx = axisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(a) * 0.5f);
    s128 qy = axisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(a) * 0.5f);
    s128 qz = axisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(a) * 0.5f);
    return func_0044C3DC(func_0044C3DC(qz, qy), qx);
}

static inline Matrix rotation(s128 q)
{
    Matrix m;
    return *func_00359E74(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

/* Places the two ends of a pointer beam: the base above the owner, and the end 20 units along the direction that is turned
 * by the limited aim angles. */
extern "C" void func_002BC434(Owner *self, s32 index)
{
    Target *target = func_002BD32C(index);
    Matrix basis, result, joint;
    s128 direction;
    if (self->flags & 0x2000) {
        Name key = D_006F8F20;
        func_002564AC(func_00268AA4(self->model), key, &joint);
        direction = joint.r[2];
    } else {
        Name key = D_006F8F40;
        func_00277D0C(self, key, &joint);
        Vec up1, up2;
        /* matching device: reserve distinct registers for the two pairs of masked writes. */
        asm("" : "=j"(up1), "=j"(up2));
        up1 = __builtin_mips5900_vsub(13, unit, unit, up1);
        up1 = __builtin_mips5900_vaddbc(2, unit, unit, 8, up1);
        up2 = __builtin_mips5900_vsub(13, unit, unit, up2);
        up2 = __builtin_mips5900_vaddbc(2, unit, unit, 8, up2);
        direction = normalize(cross((s128)up2, cross(self->direction, (s128)up1)));
    }

    f32 height = getY(joint.r[3]);
    s128 base = add(setY(self->position, height + 1.0f), joint.r[2]);
    if (self->flags & 0x4000)
        base = sub(setY(self->position, height + 4.2f), scale(joint.r[2], 2.0f));
    target->base = base;

    if (self->delay <= 0) {
        f32 sign = 1.0f;
        void *pad = func_002716BC();
        if ((u8)func_003713F8(pad, func_0035AB88(D_006F8F60)))
            sign = -1.0f;
        target->angles = add(target->angles, scale(scale(self->input, self->rate), sign));
    }

    s32 flags = self->flags;
    f32 low = -60.0f, high = 60.0f;
    if (flags & 0x400000)
        low = -15.0f;
    if (flags & 0x1000000)
        high = 15.0f;
    if (less(getZ(target->angles), low))
        target->angles = setZ(target->angles, low);
    else if (less(high, getZ(target->angles)))
        target->angles = setZ(target->angles, high);

    s128 angles = m2c_ee_vec4_bits(-(getZ(target->angles) * 0.01745329f), 0.0f, 0.0f, 0.0f);
    if (flags & 0x4000) {
        low = -60.0f;
        high = 60.0f;
        if (less(getX(target->angles), low))
            target->angles = setX(target->angles, low);
        else if (less(high, getX(target->angles)))
            target->angles = setX(target->angles, high);
        angles = setY(angles, getX(target->angles) * 0.01745329f);
    }

    basis.r[2] = direction;
    basis.r[1] = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
    basis.r[3] = (s128)unit;
    basis.r[0] = cross(direction, basis.r[1]);
    result = basis * rotation(eulerQuat(angles));
    target->end = add(target->base, scale(result.r[2], 20.0f));
}
