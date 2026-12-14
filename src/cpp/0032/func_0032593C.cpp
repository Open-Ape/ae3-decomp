// Constructor (vtable D_006B1C68): position, owner, a default range pair, an embedded body built by
// func_003539DC, and a mode member: 1 when the owner is solo, else 2 or 0 from func_00343800.
// Retail keeps both constructor copies: the base-object one (C2) at 0x0032593C and the complete-object one (C1)
// at 0x003259D8.
// Needed for the match: the mode is a member object with its own inline constructor (retail keeps its address
// in a saved register across the calls instead of the object pointer).
#include "common.h"
struct Pair {
    s32 a, b;
};
struct Owner {
    u8 pad[0x850];
    u8 solo;
};
extern "C" {
extern const Pair D_00709CA8;
s32 func_00343800(Owner *);
}
struct B_003539DC {
    u8 pad[0x120];
    B_003539DC(Owner *o);
};
struct Mode {
    s32 v;
    Mode(Owner *o) { v = o->solo ? 1 : (func_00343800(o) ? 2 : 0); }
};
struct C_006B1C60 {
    u8 pad04[0xC];
    u128 pos;
    Owner *owner;
    s32 f24;
    bool f28, f29, f2A;
    Pair range;
    u8 pad34[0xC];
    B_003539DC body;
    Mode mode;
    C_006B1C60(u128 p, Owner *o);
    virtual void key();
};

C_006B1C60::C_006B1C60(u128 p, Owner *o)
    : pos(p), owner(o), f24(0), f28(false), f29(false), f2A(false), range(D_00709CA8), body(o), mode(o)
{
}
