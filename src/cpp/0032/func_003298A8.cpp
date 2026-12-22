/* Allocates the state that follows an owner's target and fills in its defaults. Field names are inferred. */
#include "common.h"

struct Pair { s32 x, y; };

struct Target {
    u8 unk0[0x850];
    bool solo;
};

struct Owner {
    s32 unk0;
    Target *target;
};

extern "C" {
extern Pair D_0070C0A0;
extern const u128 D_0070C090;
extern u8 D_006B2330[];
}

struct State {
    void *table;
    u128 key;
    Target *target;
    s32 count;
    u8 unk28, unk29, unk2A;
    Owner *parent;
    Pair action;
    u8 unk38[0x18];
    s32 unk50;
    s32 unk54;
    bool solo;
    u8 unk59[0x17];

    State(Owner *owner)
        : target(owner->target), unk28(0), unk29(0), unk2A(0), parent(owner)
    {
        key = D_0070C090;
        s32 x = D_0070C0A0.x, y = D_0070C0A0.y;
        action.x = x;
        action.y = y;
        count = 0;
        table = D_006B2330;
        unk50 = -1;
        solo = owner->target->solo;
    }
};

extern "C" State *func_003298A8(Owner *owner)
{
    return new State(owner);
}
