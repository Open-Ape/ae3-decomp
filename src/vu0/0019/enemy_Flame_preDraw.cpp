// enemy_Flame_preDraw: with a model and the flag set, places the attachment at 0x14 on the model joint turned a quarter
// turn about z; with the debug display on, draws an arrow along that joint's x axis in red.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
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
s128 simd_Vector_make(f32, f32, f32, f32) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *) throw();
Matrix Puppet_markMatrix(void *, s32) throw();
void enemyEffect_updateMatrix(void *, Matrix *) throw();
void DbgDraw_addCapsule(DbgDraw *, u128, u128, u128, f32) throw();
}

extern bool preference_hideAll;
extern bool preference_enemy_debug;

static inline bool DebugShown()
{
    return preference_enemy_debug && !preference_hideAll;
}

static inline Matrix RotZ(f32 a, f32 zero, f32 one)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, zero, zero), r1 = simd_Vector_make(-s, c, zero, zero),
         r2 = simd_Vector_make(zero, zero, one, zero), r3 = simd_Vector_make(zero, zero, zero, one);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct Attach {
    void *model;
    s32 joint;
    u8 enabled;
    u8 pad9[0xB];
    u8 target[4];
};

extern "C" void enemy_Flame_preDraw(Attach *self)
{
    if (self->model == 0 || !self->enabled)
        return;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    Matrix result = Puppet_markMatrix(self->model, self->joint) * RotZ(1.570796371f, zero, one);
    enemyEffect_updateMatrix(&self->target, &result);
    if (DebugShown()) {
        Matrix j = Puppet_markMatrix(self->model, self->joint);
        DbgDraw &d = GetD_0072C6E0();
        v4sf dir = __builtin_mips5900_vmulf(15, F(j.r[0].q), 18.0f, dir);
        v4sf from = __builtin_mips5900_vsub(15, F(j.r[3].q), dir, from);
        DbgDraw_addCapsule(&d, j.r[3].q, Q(from), MakeVec4(one, zero, zero, one), 3.0f);
    }
}
