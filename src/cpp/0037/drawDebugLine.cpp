// drawDebugLine: when debug drawing is on (isDebugDisplayOn or D_006999B8), draws the line a->b (w set to 1) in one
// colour.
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

/* v with its w lane set to 1.0f (the game's ppacw/prot3w/pcpyld helper). */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

extern "C" s32 isDebugDisplayOn(void) throw();
extern s32 D_006999B8;
extern "C" void DbgDraw_addLine(DbgDraw *, v4si, v4si, v4si, v4si) throw();

extern "C" void drawDebugLine(v4sf a, v4si b, v4sf color)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 && D_006999B8 == 0)
        return;
    DbgDraw &d = GetD_0072C6E0();
    v4si to = SetW1(b);
    v4si from = SetW1((v4si)a);
    DbgDraw_addLine(&d, from, (v4si)color, to, (v4si)color);
}
