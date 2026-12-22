/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 holds (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(void *);
struct Matrix {
    s128 r[4];
    Matrix() { func_00441F40(this); }
};
struct Name {
    s128 lo, hi;
    s32 operator==(const Name &o) const;
};

struct Registry {
    Matrix *(**table)(Registry *, s128, Matrix *);
};

/* Layout shared with func_005DE0D4 and func_005DE900. */
struct Self {
    u8 pad0[0x158];
    void *model;
    u8 pad15C[4];
    Vec start, end;
    u8 pad180[0x40];
    s128 position;
    u8 state[0x20];
    f32 yaw;
    u8 pad1F4[0x314 - 0x1F4];
    f32 reverse;
};

extern "C" {
extern s128 D_00718910, D_00718920;
extern const char D_00718870[], D_007188A0[];
extern Vec D_00745140;
void func_0037D93C(void *, const char *);
Registry *func_00221644();
Name func_00378974(void *);
Name func_0035AB88(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(s128);
f32 func_0044C3A8(s128);
f32 func_0044C3B8(s128);
s128 func_0044C3C8(s128, f32);
s128 func_0044C3DC(s128, s128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00359E74(Matrix *, s128);
void func_00441F70(Matrix *, const void *, const void *);
}

static inline s32 same(s128 a, s128 b)
{
    s32 r;
    s128 t = m2c_ee_pceqw(a, b);
    /* matching device: reduce all four equality lanes to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}
inline s32 Name::operator==(const Name &o) const { return same(lo, o.lo) && same(hi, o.hi); }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}
static inline f32 dot(Vec a, Vec b)
{
    f32 f;
    Vec d = sum(__builtin_mips5900_vmul(15, a, b, b));
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(d));
    return f;
}
static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}
static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], p, 8, t);
}

static inline s128 axisAngle(s128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 s = func_0036DA14(half);
    Vec v = __builtin_mips5900_vmulf(15, (Vec)axis, s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8((s128)v, func_0036DBF4(half));
}
static inline s128 euler(s128 a)
{
    s128 x = axisAngle(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(a));
    s128 y = axisAngle(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(a));
    s128 z = axisAngle(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(a));
    return func_0044C3DC(func_0044C3DC(z, y), x);
}
static inline Matrix rotation(s128 q)
{
    Matrix m;
    return *func_00359E74(&m, q);
}
static inline Matrix translation(Vec t)
{
    /* matching device: the X and Y rows are s128 variables, like the matrix fields. As vectors they need one more
     * register copy, which moves the heading load in front of the vf0 copy. */
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    s128 r1 = (s128)__builtin_mips5900_pcpyud(r3, z);
    s128 r0 = (s128)__builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w((v4si)r0);
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.r[0] = (s128)r0;
    m.r[1] = (s128)r1;
    m.r[2] = (s128)r2;
    m.r[3] = (s128)w;
    return Matrix(m);
}
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" bool func_005DE210(Self *self, s128 key, Matrix *out)
{
    if (same(key, D_00718910)) {
        func_0037D93C(self->state, D_00718870);
        Matrix m;
        Registry *c = func_00221644();
        c->table[3](c, D_00718920, &m);
        m.r[3] = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
        if (!(func_00378974(self->model) == func_0035AB88(D_007188A0))) {
            Vec side = normalize(cross(normalize(sub(self->end, self->start)),
                                       (Vec)m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f)));
            if (dot(side, transform(m, (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f))) > 0.0f)
                self->reverse = 3.1415927f;
            else
                self->reverse = 0.0f;
        }
        *out = translation(add((Vec)self->position, D_00745140)) *
               rotation(euler(m2c_ee_vec4_bits(0.0f, self->yaw + self->reverse, 0.0f, 0.0f)));
        return true;
    }
    return false;
}
