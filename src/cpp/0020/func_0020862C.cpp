// func_0020862C: sets both names of the state object (function-local static built by func_004D6118 on first use,
// guard D_0072D3C8) to D_006DEFF0 and D_006DF010.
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
    Name name2;
    State() { func_004D6118(this); }
};

inline State &GetD_00772030()
{
    static State s;
    return s;
}

inline Name CopyName(const Name &n)
{
    return n;
}

extern const Name D_006DEFF0;
extern const Name D_006DF010;

extern "C" void func_0020862C(void)
{
    State &s = GetD_00772030();
    s.name = CopyName(D_006DEFF0);
    s.name2 = CopyName(D_006DF010);
}
