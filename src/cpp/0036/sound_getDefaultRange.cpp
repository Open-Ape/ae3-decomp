// sound_getDefaultRange: returns a function-local static object { bool on; f32 x, y; s32 n; } built on first use
// (static Obj obj; return &obj;). The guard D_00744CF0 and the object D_00744CF8 are written out as globals
// so they resolve to their retail addresses: guard test, construction, guard = 1.
#include "common.h"

struct Obj {
    bool on;
    f32 x;
    f32 y;
    s32 n;
    Obj() : on(true), x(20.0f), y(500.0f), n(0) {}
};

extern "C" s8 D_00744CF0;
extern "C" Obj D_00744CF8;

inline void *operator new(unsigned int, void *p) { return p; }

extern "C" Obj *sound_getDefaultRange(void)
{
    if (!D_00744CF0) {
        new (&D_00744CF8) Obj;
        D_00744CF0 = 1;
    }
    return &D_00744CF8;
}
