/* matching device: -mvu0-use-vf1-vf31 enables the matrix multiply. */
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
};

static inline v4sf operator*(const Matrix &m, v4sf p)
{
    v4sf t = p, o = p;
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, o);
    return o;
}

static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;

    /* matching device: pack the x and y float bits with ppacw. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));

    /* matching device: pack the z and w float bits with ppacw. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

struct lua_State;

extern "C" {
extern char D_006E0AB8[];
extern char D_006E16E0[];
extern char D_006E1E18[];
extern char D_006E1E28[];
extern char D_006E1E38[];
extern char D_006E1E48[];
extern char D_006E1E58[];
Key script_getName(lua_State *, int, const char *, const char *);
f32 script_getNumber(lua_State *, int, const char *, f32);
s32 script_findPlacement(const Key &);
void Matrix_construct(void *);
Matrix *Matrix_fromQuaternion(Matrix *, v4sf);
void MGSHostageEntity_create(const Key *, s32, s128, v4sf, s128, s128, s128, const Key *, const Key *, const Key *);
}

extern "C" void script_new_ent_MGSHostage(lua_State *state)
{
    Key k0 = script_getName(state, 2, D_006E0AB8, 0);
    Key k1 = script_getName(state, 2, D_006E1E18, 0);
    s32 n = (s32)script_getNumber(state, 2, D_006E1E28, 0);
    const s128 *p1 = (const s128 *)script_findPlacement(k1);
    Key k2 = script_getName(state, 2, D_006E1E38, 0);
    const s128 *p2 = (const s128 *)script_findPlacement(k2);
    Key k3 = script_getName(state, 2, D_006E16E0, 0);
    Key k4 = script_getName(state, 2, D_006E1E48, 0);
    Key k5 = script_getName(state, 2, D_006E1E58, 0);

    /* Vector roles inferred from the quaternion conversion and call order. */
    s128 position = p1[2];
    v4sf rotation = (v4sf)p1[3];
    Matrix r;
    Matrix m;
    Matrix_construct(&m);
    Matrix *rows = Matrix_fromQuaternion(&m, rotation);
    r.r[0] = rows->r[0];

    /* matching device: load the last vector into t2 between matrix rows. */
    register s128 part asm("t2") = p2[3];

    r.r[1] = rows->r[1];
    r.r[2] = rows->r[2];
    r.r[3] = rows->r[3];
    v4sf v = r * MakeVec4(0, 0, 1.0f, 1.0f);

    s128 left = p2[2];
    s128 right = p2[4];
    /* matching device: load t0 before t1 while the result stays in the VU. */
    asm("" : "+j"(v) : "r"(left));
    MGSHostageEntity_create(&k0, n, position, v, left, right, part, &k3, &k4, &k5);
}
