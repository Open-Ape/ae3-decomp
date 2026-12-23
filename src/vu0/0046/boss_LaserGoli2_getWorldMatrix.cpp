// Returns D_0072DD10 times a translation to the position at 0xF0, the matrix func_0010647C builds from the
// direction at 0x100, and the func_004585E0 stretch matrix made from (width, width, height * 0.1, 0).
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 (the constant 0, 0, 0, 1 row) read as a global register variable. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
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
    u128 r[4];
    Matrix();
};

extern "C" {
Matrix func_0010647C(u128);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
}
struct Rows {
    v4si x, y, z;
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
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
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

static inline M44 ScaleV(u128 v)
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

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Rows &b)
{
    Matrix r;
    func_00441F70(&r, &a, (const Matrix *)&b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix operator*(const Rows &a, const M44 &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
}

inline Matrix::Matrix() { func_00441F40((Rows *)this); }

struct boss_LaserGoli2 { u8 pad[0xF0]; u128 position, direction; u8 gap[0x14]; f32 height, width; };
extern "C" Matrix D_0072DD10;
extern "C" Matrix *func_004585E0(Matrix *, u128);

static inline Matrix Stretch(u128 v)
{
    Matrix mat;
    return Matrix(*func_004585E0(&mat, v));
}

extern "C" Matrix boss_LaserGoli2_getWorldMatrix(boss_LaserGoli2 *p)
{
    return D_0072DD10 * Translate(p->position) * func_0010647C(p->direction) * Stretch(MakeVec4(p->width, p->width, p->height * 0.1f, 0.0f));
}
