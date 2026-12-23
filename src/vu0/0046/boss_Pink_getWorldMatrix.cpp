#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the two pairs of float lanes */
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void func_00441F40(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (v2di)r0;
    m.y = (v2di)r1;
    m.z = (v2di)r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct M44 {
    v4sf r0, r1, r2, r3;
};
struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};
static inline M44 Scale(u128 v)
{
    ScaleMatrix m;
    M44 t;
    func_00441F40((Rows *)&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}
static inline Matrix operator*(const Matrix &a, const M44 &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}

static inline Matrix operator*(const Rows &a, const Rows &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
}

struct Rotation { v4sf row[4]; };
extern "C" Rotation *func_0010647C(Rotation *, v4sf);

static inline Rotation Rotate(u128 axis)
{
    Rotation m;
    func_0010647C(&m, (v4sf)axis);
    return m;
}

static inline Matrix operator*(const Matrix &a, const Rotation &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}

struct boss_Pink {
    u8 pad[0xF0];
    u128 position, axis, scale;
    u8 pad120[0x20];
    u8 pad140[0x2948];
    f32 height;
};

extern "C" Matrix boss_Pink_getWorldMatrix(boss_Pink *self)
{
    return Translate(self->position) * Translate(MakeVec4(0, self->height, 0, 0)) * Rotate(self->axis) * Scale(self->scale);
}
