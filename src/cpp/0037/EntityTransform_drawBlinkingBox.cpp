// EntityTransform_drawBlinkingBox: when debug drawing is on and the blink phase of t is in its first part, draws the matrix
// EntityTransform_makeMatrix gives for the object in one colour.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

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

struct Matrix;
struct Obj;
extern "C" s32 isDebugDisplayOn(void) throw();
extern "C" void DbgDraw_setDepthWrite(DbgDraw *, s32) throw();
extern "C" void DbgDraw_setDepthTest(DbgDraw *, s32) throw();
extern "C" void DbgDraw_addBox(DbgDraw *, const Matrix *, v4si, s32) throw();
extern "C" const Matrix *EntityTransform_makeMatrix(Obj *) throw();

static inline f32 reduce_period(f32 value, f32 period)
{
    f32 q = value / period;
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

extern "C" void EntityTransform_drawBlinkingBox(Obj *obj, v4si color, f32 t)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 || !(reduce_period(t * 60.0f, 60.0f) < 45.0f))
        return;
    DbgDraw &d = GetD_0072C6E0();
    DbgDraw_setDepthWrite(&d, 1);
    DbgDraw_setDepthTest(&d, 1);
    DbgDraw_addBox(&d, EntityTransform_makeMatrix(obj), color, 0);
}
