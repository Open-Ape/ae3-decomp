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

/* Gives the seconds left in the current alarm state, for the counter on the screen. */
extern "C" f32 mgsStage_getAlertTime()
{
    return GetState().value;
}
