// func_00379E7C: draws a line from *from with the debug draw context (a function-local static built by func_002478EC
// on first use, guard D_0072C6C8) through func_00247A9C.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DebugDraw;
extern "C" void func_002478EC(DebugDraw *) throw();
extern "C" void func_00247A9C(DebugDraw *, v4si, v4si, v4si, v4si) throw();

struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { func_002478EC(this); }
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

extern "C" void func_00379E7C(const v4si *from, v4si color, v4si to)
{
    Scope scope;
    func_00247A9C(&GetD_0072C6E0(), *from, color, to, color);
}
