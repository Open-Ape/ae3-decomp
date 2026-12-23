// func_00379FD0: when debug drawing is on and the blink phase of t is in its first part, draws the matrix
// func_0037A1CC gives for the object in one colour.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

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

struct Matrix;
struct Obj;
extern "C" s32 isDebugDisplayOn(void) throw();
extern "C" void func_00248AF4(DbgDraw *, s32) throw();
extern "C" void func_00248B10(DbgDraw *, s32) throw();
extern "C" void func_00247C1C(DbgDraw *, const Matrix *, v4si, s32) throw();
extern "C" const Matrix *func_0037A1CC(Obj *) throw();

static inline f32 reduce_period(f32 value, f32 period)
{
    f32 q = value / period;
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

extern "C" void func_00379FD0(Obj *obj, v4si color, f32 t)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 || !(reduce_period(t * 60.0f, 60.0f) < 45.0f))
        return;
    DbgDraw &d = GetD_0072C6E0();
    func_00248AF4(&d, 1);
    func_00248B10(&d, 1);
    func_00247C1C(&d, func_0037A1CC(obj), color, 0);
}
