// Constructor of a holder that allocates its 80-byte state: the state's base part is built by func_001EC550, then
// it takes the owner and clears its counters and vector. Retail keeps both constructor copies: the base-object one
// (C2) at 0x001ECD80 and the complete-object one (C1) at 0x001ECDEC.
#include "common.h"
typedef unsigned int size_t;

struct State_001ECD80;
extern "C" {
void *func_0041B800(size_t) throw();
void func_001EC550(State_001ECD80 *) throw();
}

struct State_001ECD80 {
    u8 base[0x30];
    s32 owner;
    s32 f34;
    s32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[4];
    void Reset(f32 v)
    {
        f34 = 0;
        f38 = 0;
        f48 = v;
        f44 = v;
        f40 = v;
        f3C = v;
    }
    static void *operator new(size_t n) { return func_0041B800(n); }
    State_001ECD80() { func_001EC550(this); }
};

struct B_001ECD80 {
    State_001ECD80 *state;
    B_001ECD80(s32 owner);
};

B_001ECD80::B_001ECD80(s32 owner)
{
    State_001ECD80 *s = new State_001ECD80;

    s->owner = owner;
    state = s;
    s->Reset(0.0f);
}
