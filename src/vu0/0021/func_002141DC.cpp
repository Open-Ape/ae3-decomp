#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
};

struct Matrix {
    v4sf r[4];
    Matrix() {}
    Matrix &operator=(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; return *this; }
};

static inline v4sf operator*(const Matrix &m, v4sf p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, o);
    return o;
}

static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: ppacw lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: ppacw lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E1E68[];
extern char D_006E1E78[];
extern char D_006E1E80[];
extern char D_006E1E88[];
Key func_0020D70C(void *, int, const char *, const char *);
f32 func_0020D9C8(void *, int, const char *, f32);
s128 *func_0020D514(const Key *);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_002C3FA4(const Key *, s128, v4sf, f32, f32, f32, f32);

void func_002141DC(void *state)
{
    Key k0 = func_0020D70C(state, 2, D_006E0AB8, 0);
    Key k1 = func_0020D70C(state, 2, D_006E0AC0, 0);
    s128 *p = func_0020D514(&k1);
    s128 rot = p[2];
    s128 pos = p[3];
    Matrix r;
    Matrix m;
    func_00441F40(&m);
    r = *func_00359E74(&m, pos);
    v4sf v = r * MakeVec4(0, 0, 1.0f, 1.0f);
    f32 a = func_0020D9C8(state, 2, D_006E1E68, 0);
    f32 b = func_0020D9C8(state, 2, D_006E1E78, 0);
    f32 c = func_0020D9C8(state, 2, D_006E1E80, 0);
    f32 d = func_0020D9C8(state, 2, D_006E1E88, 0);
    func_002C3FA4(&k0, rot, v, a, b, c, d);
}
}
