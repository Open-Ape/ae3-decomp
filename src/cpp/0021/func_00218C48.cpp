#include "common.h"

struct Name {
    u128 first, second;
};
struct Key {
    u128 first, second;
    Key(const Name &n) : first(n.first), second(n.second) {}
};
extern u8 D_006E0AB8[];

extern "C" Name func_0020D70C(void *L, s32 idx, void *def, s32 flags);
extern "C" void *func_003734F8(Key);
extern "C" void lua_pushlightuserdata(void *L, void *p);

extern "C" s32 func_00218C48(void *L)
{
    lua_pushlightuserdata(L, func_003734F8(func_0020D70C(L, 2, D_006E0AB8, 0)));
    return 1;
}
