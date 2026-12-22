#include "common.h"

struct Range { s32 a, b; };
struct Target { s128 position, pad; f32 height; };

extern "C" {
extern f32 D_00635484;
extern char D_006B35B0[];
extern const s128 D_007105A0;
extern const Range D_007105B0;
}

struct Timer {
    s32 frames;
    void set(f32 seconds)
    {
        f32 t = (s32)(seconds * D_00635484) + 0.499999f;
        frames = (s32)(t * D_00635484 * 0.0166666657f);
    }
};

struct State {
    void *vtable;
    s128 key;
    void *owner;
    s32 count;
    u8 f28, f29, f2A;
    Range range;
    Timer timer;
    u8 pad38;
    bool mode;
    f32 height;
    s128 position;
    State(void *o, const Target *t, bool m)
    {
        f28 = 0;
        f29 = 0;
        f2A = 0;
        vtable = D_006B35B0;
        key = D_007105A0;
        count = 0;
        owner = o;
        height = t->height;
        range.a = D_007105B0.a;
        range.b = D_007105B0.b;
        position = t->position;
        timer.frames = 0;
        mode = m;
        timer.set(m ? 0.2f : 0.5f);
    }
};

extern "C" State *func_0033DDE8(void *owner, const Target *target, bool mode)
{
    return new State(owner, target, mode);
}
