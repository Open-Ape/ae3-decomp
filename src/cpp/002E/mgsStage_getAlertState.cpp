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

/* Tells the state of the alarm: 0 calm, 1 somebody has noticed something, 2 alarm, 3 the guards still search. */
extern "C" s32 mgsStage_getAlertState()
{
    return GetState().f0;
}
