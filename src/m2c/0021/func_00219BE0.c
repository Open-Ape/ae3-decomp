#include "common.h"
extern u8 D_00649910[];
f32 lua_tonumber(void *, int);
void lua_pushboolean(void *, int);
int func_00219BE0(void *L)
{
    int i = (int)lua_tonumber(L, 1);
    lua_pushboolean(L, D_00649910[204 + i]);
    return 1;
}
