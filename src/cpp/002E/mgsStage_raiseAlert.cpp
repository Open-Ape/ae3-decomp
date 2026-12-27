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

/* Guards and cameras report here in each frame that they notice the player: 1 suspicion, 2 alarm; an alarm is not
 * lowered in the same frame. */
extern "C" void mgsStage_raiseAlert(s32 mode)
{
    State &s = GetState();
    if (s.mode != 2)
        s.mode = mode;
}
