// func_0019A17C: with a model and the flag set, places the attachment at 0x14 on the model joint turned a quarter
// turn about z; with the debug display on, draws an arrow along that joint's x axis in red.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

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
    Vec4 r[4];
    Matrix() throw();
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w) throw();
f32 func_0036DA14(f32) throw();
f32 func_0036DBF4(f32) throw();
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *) throw();
Matrix func_00277DA8(void *, s32) throw();
void func_0018BFA4(void *, Matrix *) throw();
void func_002480B8(DbgDraw *, u128, u128, u128, f32) throw();
}

extern bool D_006354E0;
extern bool D_006354E9;

static inline bool DebugShown()
{
    return D_006354E9 && !D_006354E0;
}

static inline Matrix RotZ(f32 a, f32 zero, f32 one)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, zero, zero), r1 = func_0044BD3C(-s, c, zero, zero),
         r2 = func_0044BD3C(zero, zero, one, zero), r3 = func_0044BD3C(zero, zero, zero, one);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Attach {
    void *model;
    s32 joint;
    u8 enabled;
    u8 pad9[0xB];
    u8 target[4];
};

extern "C" void func_0019A17C(Attach *self)
{
    if (self->model == 0 || !self->enabled)
        return;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    Matrix result = func_00277DA8(self->model, self->joint) * RotZ(1.570796371f, zero, one);
    func_0018BFA4(&self->target, &result);
    if (DebugShown()) {
        Matrix j = func_00277DA8(self->model, self->joint);
        DbgDraw &d = GetD_0072C6E0();
        v4sf dir = __builtin_mips5900_vmulf(15, F(j.r[0].q), 18.0f, dir);
        v4sf from = __builtin_mips5900_vsub(15, F(j.r[3].q), dir, from);
        func_002480B8(&d, j.r[3].q, Q(from), MakeVec4(one, zero, zero, one), 3.0f);
    }
}
