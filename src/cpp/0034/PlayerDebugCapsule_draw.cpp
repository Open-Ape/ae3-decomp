// PlayerDebugCapsule_draw: draws the object between from and to (w set to 1) in the colour playerDebug_getColor gives for its id.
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

struct Seg {
    u8 pad0[4];
    s32 id;
    u8 pad8[8];
    v4si from;
    v4si to;
    f32 size;
};

extern "C" v4si playerDebug_getColor(s32) throw();
extern "C" void DbgDraw_addCapsule(DbgDraw *, v4si, v4si, v4si, f32) throw();

extern "C" void PlayerDebugCapsule_draw(Seg *seg)
{
    Scope scope;
    v4si color = playerDebug_getColor(seg->id);
    v4si to = SetW1(seg->to);
    v4si from = SetW1(seg->from);
    DbgDraw_addCapsule(&GetD_0072C6E0(), from, to, color, seg->size);
}
