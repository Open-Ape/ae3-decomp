#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Lane;
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    Lane operator[](s32 i);
};
struct Matrix {
    Vec4 row[4];
    Matrix();
};

/* A capsule collision shape: a sphere (center, and the radius in the fourth lane) swept along a direction. */
struct CapsuleShape {
    u8 pad0[0x20];
    Vec4 start;
    Vec4 delta;
};

extern "C" {
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044BD80(u128, s32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359EF8(Matrix *, u128, u128, u128);
Matrix *func_00359F44(Matrix *, const Matrix *);
void func_00247C64(DbgDraw *, const Matrix *, u128, s32);
void func_00247A9C(DbgDraw *, u128, u128, u128, u128);
}

static inline f32 Low(u128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* A reference to one float lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
    f32 get() const
    {
        u128 t;
        /* matching device: preserve the shift latency before extracting the selected lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        return Low(t);
    }
};
inline Lane Vec4::operator[](s32 i) { return Lane(this, i); }

/* The low words of two floats side by side. */
static inline u128 Pair(f32 a, f32 b)
{
    u128 r;
    /* matching device: pack the float bits without a conversion. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(b), "r"(a));
    return r;
}
static inline u128 Join(u128 xy, u128 zw) { return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy); }

/* matching device: a separate copy of a constant, so its load stays after the call before it. */
static inline f32 Keep(f32 v)
{
    f32 r;
    asm("" : "=f"(r) : "0"(v));
    return r;
}

static inline v4sf Vf(u128 a) { return (v4sf)a; }
static inline u128 Add(const Vec4 &a, const Vec4 &b)
{
    v4sf t = __builtin_mips5900_vadd(15, Vf(a.q), Vf(b.q), t);
    return (u128)t;
}

static inline f32 Length(const Vec4 &v)
{
    v4sf d = __builtin_mips5900_vmul(15, Vf(v.q), Vf(v.q), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(Low((u128)d));
}

/* Both matrices are built from the constant (0, 0, 0, 1) in vf0. */
static inline Matrix Identity()
{
    Matrix m;
    v2di zero = (v2di)(__int128_t)0;
    v2di row3 = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di row1 = __builtin_mips5900_pcpyud(row3, zero);
    v4si row0 = __builtin_mips5900_prot3w((v4si)row1);
    v4si row2 = __builtin_mips5900_prot3w(row0);
    m.row[0].q = (u128)row0;
    m.row[1].q = (u128)row1;
    m.row[2].q = (u128)row2;
    m.row[3].q = (u128)row3;
    return Matrix(m);
}

static inline Matrix Translation(u128 v)
{
    Matrix m;
    v2di zero = (v2di)(__int128_t)0;
    v2di row3 = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di row1 = __builtin_mips5900_pcpyud(row3, zero);
    v4si row0 = __builtin_mips5900_prot3w((v4si)row1);
    v4si row2 = __builtin_mips5900_prot3w(row0);
    v4sf w;
    w = __builtin_mips5900_vmove(7, Vf(v), w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.row[0].q = (u128)row0;
    m.row[1].q = (u128)row1;
    m.row[2].q = (u128)row2;
    m.row[3].q = (u128)w;
    return Matrix(m);
}

static inline Matrix LookAt(u128 from, u128 target, u128 up)
{
    Matrix m;
    return Matrix(*func_00359EF8(&m, from, target, up));
}

static inline Matrix Inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*func_00359F44(&m, &a));
}

/* one and none are the constants 1 and (0, 0), shared with the caller. */
static inline Matrix RotX(f32 a, f32 one, u128 none)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = Join(Pair(one, 0.0f), none), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, one);
    m.row[0].q = r0;
    m.row[1].q = r1;
    m.row[2].q = r2;
    m.row[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline bool Vertical(Vec4 &v)
{
    if (v[0].get() == 0.0f && v[2].get() == 0.0f) return true;
    return false;
}

/* Draws the capsule in the given color, and its axis as a line. */
extern "C" void func_00241CC0(CapsuleShape *self, u128 color)
{
    f32 radius = self->start[3].get();
    Matrix scale, world;
    v4sf mid = __builtin_mips5900_vmulf(15, Vf(self->delta.q), 0.5f, mid);
    mid = __builtin_mips5900_vadd(15, Vf(self->start.q), mid, mid);
    u128 center = (u128)mid;
    if (Vertical(self->delta)) {
        world = Translation(center);
        world.row[0][0] = radius;
        world.row[1][1] = Length(self->delta);
        world.row[2][2] = radius;
    } else {
        scale = Identity();
        f32 quarterTurn = Keep(1.5707964f);
        f32 one;
        /* matching device: an earlier use of the variable keeps the load of 1 after the matrix stores. */
        asm("" : "=f"(one));
        asm("" : "=m"(scale.row[2].q) : "f"(one), "m"(scale.row[2].q));
        one = 1.0f;
        scale.row[0][0] = radius;
        scale.row[1][1] = Length(self->delta);
        scale.row[2][2] = radius;
        u128 eye = self->start.q;
        u128 none;
        /* matching device: as Pair(0, 0); the memory operand keeps it after the scale is complete. */
        asm("ppacw %0,%1,%2" : "=r"(none) : "r"(0.0f), "r"(0.0f), "m"(scale.row[2].q));
        u128 up = Join(Pair(0.0f, -1.0f), none);
        world = LookAt(center, eye, up);
        world = Inverse(world);
        world = world * RotX(quarterTurn, one, none) * scale;
    }
    DbgDraw &draw = GetD_0072C6E0();
    func_00247C64(&draw, &world, color, 0);
    func_00247A9C(&draw, self->start.q, color, Add(self->start, self->delta), color);
}
