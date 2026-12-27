#include "common.h"

typedef struct {
    s32 id;
    void *items[32];
} Args;

f32 lua_tonumber(void *, int);
s32 lua_gettop(void *);
void *lua_touserdata(void *, int);
void lua_pushlightuserdata(void *, void *);
void *OrderSequence_create(Args *);

s32 script_c_order(void *state)
{
    /* matching device: -fforce-addr retains the stack base in the clear loop. */
    Args args;
    u32 i;
    Args *p = &args;
    s32 j;

    p->id = -1;
    for (i = 0; i < 32u; ++i) {
        p->items[i] = NULL;
    }
    args.id = (s32)lua_tonumber(state, 1);
    for (j = 0; j < lua_gettop(state) - 1; ++j) {
        args.items[j] = lua_touserdata(state, j + 2);
    }
    lua_pushlightuserdata(state, OrderSequence_create(&args));
    return 1;
}
