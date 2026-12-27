// EntityTransform_drawLineTo: draws a line from *from with the debug draw context (a function-local static built by DbgDraw_construct
// on first use, guard D_0072C6C8) through DbgDraw_addLine.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DebugDraw;
extern "C" void DbgDraw_construct(DebugDraw *) throw();
extern "C" void DbgDraw_addLine(DebugDraw *, v4si, v4si, v4si, v4si) throw();

struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &GetD_0072C6E0()
{
    static DebugDraw s;
    return s;
}

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

extern "C" void EntityTransform_drawLineTo(const v4si *from, v4si color, v4si to)
{
    Scope scope;
    DbgDraw_addLine(&GetD_0072C6E0(), *from, color, to, color);
}
