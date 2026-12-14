// func_00208260: sets the name of the state object (a function-local static built by func_004D6118 on first use,
// guard D_0072D3C8) to D_006DEED0 and stores the argument in fields[2].
// The name goes through an inline function returning Name by value: its unused return slot is the 32 bytes of
// retail's 0x40 frame, and the local static gives retail's store order.
#include "common.h"

struct Name {
    u128 a, b;
};

struct State;
extern "C" void func_004D6118(State *);

struct State {
    Name name;
    u8 gap[0x84];
    s32 fields[3];
    State() { func_004D6118(this); }
};

extern const Name D_006DEED0;

inline State &GetD_00772030()
{
    static State s;
    return s;
}

inline Name CopyName(const Name &n)
{
    return n;
}

extern "C" void func_00208260(s32 arg)
{
    State &s = GetD_00772030();
    s.name = CopyName(D_006DEED0);
    s.fields[2] = arg;
}
