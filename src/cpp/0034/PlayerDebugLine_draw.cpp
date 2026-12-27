// PlayerDebugLine_draw: draws the segment from->to of the object in the colour playerDebug_getColor gives for its id.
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

struct Seg {
    u8 pad0[4];
    s32 id;
    u8 pad8[8];
    v4si from;
    v4si to;
};

extern "C" v4si playerDebug_getColor(s32) throw();
extern "C" void DbgDraw_addLine(DbgDraw *, v4si, v4si, v4si, v4si) throw();

extern "C" void PlayerDebugLine_draw(Seg *seg)
{
    Scope scope;
    v4si color = playerDebug_getColor(seg->id);
    v4si to = seg->to;
    v4si from = seg->from;
    DbgDraw_addLine(&GetD_0072C6E0(), from, color, to, color);
}
