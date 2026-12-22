/* matching device: -fforce-addr keeps the slot loop indexed and orders the last key stores. */
#include "common.h"

struct Name {
    u128 lo, hi;
};

/* Partial layout. Field names are placeholders. */
struct State {
    s32 active;
    s32 field4;
    s32 pad8[5];
    s32 values[8];
    s32 slots[12];
    s32 field6C;
    s32 field70;
    s32 field74;
    s32 field78;
};

extern "C" {
extern State D_00649910;
extern const Name D_006E9290, D_006E92B0, D_006E92D0, D_006E92F0, D_006E9310, D_006E9330;
void *func_002716BC();
void func_003714F4(void *, const Name &, const Name &);
void func_0026FB24(State *, s32);
}

/* The local copies alternate between two stack slots from one call to the next. */
static inline void setName(void *table, const Name &name, const Name &text)
{
    Name key = name;
    Name value = text;
    func_003714F4(table, key, value);
}

/* Resets the player status for a new game. */
extern "C" void func_0023736C()
{
    State *state = &D_00649910;
    void *table = func_002716BC();

    setName(table, D_006E9290, D_006E92B0);
    setName(table, D_006E92D0, D_006E92F0);
    setName(table, D_006E9310, D_006E9330);

    for (s32 i = 0; i < 12; i++)
        state->slots[i] = 2;
    for (s32 i = 0; i < 8; i++)
        state->values[i] = 2;
    state->field70 = 2;
    state->field78 = 1;
    state->field74 = 4;
    state->field6C = 7;
    state->field4 = 0;
#ifndef VERSION_SCPS_15096
    func_0026FB24(state, 0);
#endif
}
