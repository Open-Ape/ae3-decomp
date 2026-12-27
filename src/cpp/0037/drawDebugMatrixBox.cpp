// drawDebugMatrixBox: when debug drawing is on (isDebugDisplayOn or D_006999B8), draws the matrix in one colour.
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
extern "C" s32 isDebugDisplayOn(void) throw();
extern s32 D_006999B8;
extern "C" void DbgDraw_setDepthWrite(DbgDraw *, s32) throw();
extern "C" void DbgDraw_setDepthTest(DbgDraw *, s32) throw();
extern "C" void DbgDraw_addBox(DbgDraw *, const Matrix *, v4si, s32) throw();

extern "C" void drawDebugMatrixBox(const Matrix *m, v4si color)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 && D_006999B8 == 0)
        return;
    DbgDraw &d = GetD_0072C6E0();
    DbgDraw_setDepthWrite(&d, 1);
    DbgDraw_setDepthTest(&d, 1);
    DbgDraw_addBox(&d, m, color, 0);
}
