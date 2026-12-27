#include "common.h"

struct Name {
    u128 first, second;
};
struct Key {
    u128 first, second;
    Key(const Name &n) : first(n.first), second(n.second) {}
};
extern u8 D_006E0AB8[];

extern "C" Name script_getName(void *L, s32 idx, void *def, s32 flags);
extern "C" void *OrderMonkeyCapWait_create(Key);
extern "C" void lua_pushlightuserdata(void *L, void *p);

extern "C" s32 script_c_ctrl_monkey_cap_wait(void *L)
{
    lua_pushlightuserdata(L, OrderMonkeyCapWait_create(script_getName(L, 2, D_006E0AB8, 0)));
    return 1;
}
