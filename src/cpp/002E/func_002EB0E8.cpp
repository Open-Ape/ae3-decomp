#include "common.h"

struct Name {
    u128 a, b;
};

struct Entry {
    Name name;
    s32 id;
    Entry()
    {
        Name z;
        z.a = 0;
        z.b = 0;
        name = z;
        id = -1;
    }
};

struct State {
    s32 f0;
    s32 mode;
    f32 value;
    s32 fC;
    Entry entry;
};

inline State &GetState()
{
    static State s;
    return s;
}

extern "C" void func_002EB0E8(s32 mode)
{
    State &s = GetState();
    if (s.mode != 2)
        s.mode = mode;
}
