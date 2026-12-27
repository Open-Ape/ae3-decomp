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
extern char D_006E1E98[];
extern char D_006E1EB0[];
extern char D_006E1EB8[];
extern char D_006E1EC0[];
extern char D_006E1EC8[];
extern char D_006E1ED8[];
Key script_getName(void *, int, const char *, const char *);
f32 script_getNumber(void *, int, const char *, f32);
s128 *script_findPlacement(const Key *);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void MGSMonicaEntity_create(const Key *, s128, v4sf, v4sf, f32, f32, f32);
}

/* matching device: VU constant vector */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

extern "C" void script_new_ent_MGSMonica(void *state)
{
    Key k0 = script_getName(state, 2, D_006E0AB8, 0);
    Key k1 = script_getName(state, 2, D_006E1E98, 0);
    Key k2 = script_getName(state, 2, D_006E1EB0, 0);
    Key k3 = script_getName(state, 2, D_006E1EB8, 0);
    s128 *p1 = script_findPlacement(&k1);
    s128 *p2 = script_findPlacement(&k2);
    s128 *p3 = script_findPlacement(&k3);
    s128 rot = p1[2];
    s128 pos = p1[3];
    Matrix r;
    Matrix m;
    Matrix_construct(&m);
    r = *Matrix_fromQuaternion(&m, pos);
    v4sf v = r * MakeVec4(0, 0, 1.0f, 1.0f);
    v4sf dir = normalized(__builtin_mips5900_vsub(15, (v4sf)p3[2], (v4sf)p2[2], dir));
    f32 a = script_getNumber(state, 2, D_006E1EC0, 0);
    f32 b = script_getNumber(state, 2, D_006E1EC8, 0);
    f32 c = script_getNumber(state, 2, D_006E1ED8, 0);
    MGSMonicaEntity_create(&k0, rot, v, dir, a, b, c);
}
