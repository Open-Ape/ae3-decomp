// func_00379EF8: when debug drawing is on, draws the object's matrix (at +0x30 when the flag is set, else the one
// func_0037A1CC gives) in one colour.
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
extern s32 D_006999B8;
extern "C" void func_00248AF4(DbgDraw *, s32) throw();
extern "C" void func_00248B10(DbgDraw *, s32) throw();
extern "C" void func_00247C1C(DbgDraw *, const Matrix *, v4si, s32) throw();
extern "C" const Matrix *func_0037A1CC(Obj *) throw();

extern "C" void func_00379EF8(Obj *obj, v4si color, u8 local)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 && D_006999B8 == 0)
        return;
    DbgDraw &d = GetD_0072C6E0();
    func_00248AF4(&d, 1);
    func_00248B10(&d, 1);
    if (local)
        func_00247C1C(&d, (const Matrix *)((u8 *)obj + 0x30), color, 0);
    else
        func_00247C1C(&d, func_0037A1CC(obj), color, 0);
}
