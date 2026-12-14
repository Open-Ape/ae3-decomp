// func_005D0BFC: prints the switch counter at the object, then draws its matrix scaled by 5 in blue (state 3) or red.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vf0 asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    v4sf v;
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
    Matrix(const Matrix &m)
    {
        r[0].v = m.r[0].v;
        r[1].v = m.r[1].v;
        r[2].v = m.r[2].v;
        r[3].v = m.r[3].v;
    }
};

extern "C" {
Matrix *func_00441F70(Matrix *dst, const Matrix *a, const Matrix *b) throw();
v4sf func_0044BD3C(f32 x, f32 y, f32 z, f32 w) throw();
void func_0037A598(v4si pos, const char *fmt, s32 v) throw();
const Matrix *func_0037A1CC(void *) throw();
void func_00248AF4(DbgDraw *, s32) throw();
void func_00248B10(DbgDraw *, s32) throw();
void func_00247C1C(DbgDraw *, const Matrix *, v4si, s32) throw();
}

/* A scale matrix: the diagonal of (k, k, k) and w = 1. */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = func_0044BD3C(k, k, k, 0.0f);
    m.r[0].v = __builtin_mips5900_vsub(14, s, s, s);
    m.r[1].v = __builtin_mips5900_vsub(13, s, s, s);
    m.r[2].v = __builtin_mips5900_vsub(11, s, s, s);
    v4sf w = vf0;
    m.r[3].v = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Switch {
    u8 pad[0x60];
    s32 counter;
    u8 pad2[0x7C - 0x64];
    s32 state;
    u8 pad3[0xA0 - 0x80];
    v4si pos;
};

extern "C" void func_005D0BFC(Switch *o)
{
    Scope scope;
    s32 counter = o->counter;
    v4si pos = o->pos;
    func_0037A598(pos, "CounterSwitch : %d\n", counter);
    DbgDraw &d = GetD_0072C6E0();
    func_00248AF4(&d, 1);
    func_00248B10(&d, 1);
    v4si color;
    if (o->state == 3)
        color = MakeVec4(0.0f, 0.0f, 1.0f, 1.0f);
    else
        color = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
    Matrix m = *func_0037A1CC(&o->pos) * Scale(5.0f);
    func_00247C1C(&d, &m, color, 0);
}
