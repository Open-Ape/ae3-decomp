/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Rows {
    u128 x, y, z, w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Matrix {
    u128 r[4];
    Matrix();
};

struct boss_Gimmic {
    struct Methods {
        u8 pad0[0x2C];
        Matrix (*matrix)(boss_Gimmic *); /* 0x2C */
    } *vt;
    u8 pad4[0xEC];
    u128 position;   /* 0x0F0 */
    u8 pad100[0x24];
    f32 depth;       /* 0x124 */
    void *model;     /* 0x128 */
};

extern "C" {
void func_00267F8C(void *, const Matrix *);
void func_0028572C(s32, u128, const Rows *, u128, boss_Gimmic *, s32);
void func_00441F40(void *);
void func_00441F70(Matrix *, const void *, const void *);
}

inline Matrix::Matrix() { func_00441F40(this); }

/* matching device: pack the scalar lanes without a memory round trip. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf xyz = (v4sf)t;
    v4sf w;
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = (u128)w;
    return Rows(m);
}

template <class A, class B> static inline Matrix Multiply(const A &a, const B &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Rows Identity()
{
    Rows m;
    func_00441F40(&m);
    v2di zero = (v2di)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud((v2di)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Rows(m);
}

/* Moves the model along its Z axis by the object's depth, then makes a call with a point 20 units to the side. */
extern "C" void boss_Gimmic_doPreDraw(boss_Gimmic *self)
{
    Matrix m = self->vt->matrix(self);
    m = Multiply(m, Translate(MakeVec4(0.0f, 0.0f, self->depth, 0.0f)));
    func_00267F8C(self->model, &m);
    u128 size = MakeVec4(5.0f, 70.0f, 15.0f, 0.0f);
    Rows axes = Identity();
    v4sf offset = (v4sf)MakeVec4(20.0f, 0.0f, 0.0f, 0.0f);
    v4sf at = (v4sf)self->position;
    at = __builtin_mips5900_vsub(15, at, offset, at);
    func_0028572C(1, (u128)at, &axes, size, self, 0);
}
