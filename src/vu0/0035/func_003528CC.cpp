#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern "C" void func_00441F40(void *) throw();

struct Matrix {
    v4sf row[4];
    void Identity() throw() { func_00441F40(this); }
};

struct Body {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual s32 GetNode(u128 name, Matrix *m);
    u8 pad[0x2C];
    v4sf pos;
};

extern "C" u128 D_007133D0;

extern "C" v4sf func_003528CC(Body *b)
{
    Matrix m;

    m.Identity();
    if (b->GetNode(D_007133D0, &m) & 0xFF)
        return m.row[3];
    {
        v4sf up = (v4sf)Vec4(0.0f, 6.0f, 0.0f, 0.0f);
        return __builtin_mips5900_vadd(15, b->pos, up, up);
    }
}
