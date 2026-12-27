// CounterSwitchEntity_draw: prints the switch counter at the object, then draws its matrix scaled by 5 in blue
// (state 3) or red.
#include "game/entity/CounterSwitchEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vf0 asm("vf0");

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
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b) throw();
s128 simd_Vector_make(f32, f32, f32, f32) throw();
void drawDebugTextAt(v4si pos, const char *fmt, s32 v) throw();
const Matrix *EntityTransform_makeMatrix(void *) throw();
void DbgDraw_setDepthWrite(DbgDraw *, s32) throw();
void DbgDraw_setDepthTest(DbgDraw *, s32) throw();
void DbgDraw_addBox(DbgDraw *, const Matrix *, v4si, s32) throw();
}

/* A scale matrix: the diagonal of (k, k, k) and w = 1. */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = (v4sf)simd_Vector_make(k, k, k, 0.0f);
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
    Matrix_multiply(&r, &a, &b);
    return r;
}

extern "C" void CounterSwitchEntity_draw(CounterSwitchEntity *self)
{
    Scope scope;
    s32 counter = self->trigger.count;
    v4si pos = (v4si)self->transform.position.quad;
    drawDebugTextAt(pos, "CounterSwitch : %d\n", counter);
    DbgDraw &d = GetD_0072C6E0();
    DbgDraw_setDepthWrite(&d, 1);
    DbgDraw_setDepthTest(&d, 1);
    v4si color;
    if (self->phase == 3)
        color = MakeVec4(0.0f, 0.0f, 1.0f, 1.0f);
    else
        color = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
    Matrix m = *EntityTransform_makeMatrix(&self->transform) * Scale(5.0f);
    DbgDraw_addBox(&d, &m, color, 0);
}
