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

/* matching device: share the inline accessor and its guarded local static. */
inline State &GetState()
{
    static State s;
    return s;
}

struct Current { u128 id; bool valid; };
struct Number { u128 id; s32 value; };
extern Current D_00693E50[2];
extern Number D_00693E90[2];
/* matching device: separate symbols keep the second IDs at distinct bases. */
extern u128 D_00693E70, D_00693EB0;
extern u8 D_00635548;
extern "C" void MGSAlert_update(State *);

/* At the end of each frame, unless the world stands still, steps the alarm and hands the last sighting of the player
 * and the last shot or explosion on to the guards. */
extern "C" void MGSAlertTask_step()
{
    if (!D_00635548) {
        MGSAlert_update(&GetState());
        D_00693E70 = D_00693E50[0].id;
        D_00693E50[1].valid = D_00693E50[0].valid;
        D_00693EB0 = D_00693E90[0].id;
        D_00693E50[0].valid = 0;
        D_00693E90[1].value = D_00693E90[0].value;
        D_00693E90[0].value = -1;
    }
}
