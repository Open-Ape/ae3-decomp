#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"((v4si)v)); /* matching device: asm helper */
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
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

struct Obj29C {
    u8 pad0[0x40];
    u128 pos;
    u8 pad50[0x20];
    u128 rot;
};

extern "C" {
const Matrix *func_00359E74(Matrix *m, u128 v);
}

extern "C" Matrix func_0029C8C0(Obj29C *self)
{
    u128 v = self->rot;
    Matrix m;
    Matrix r = *func_00359E74(&m, v);
    r.r[3].q = SetW(self->pos, 1.0f);
    return r;
}
