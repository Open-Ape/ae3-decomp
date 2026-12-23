#include "common.h"
extern u8 D_00649910[];
f32 lua_tonumber(void *, int);
void lua_pushboolean(void *, int);
int script_get_capture_flag(void *L)
{
    int i = (int)lua_tonumber(L, 1);
    lua_pushboolean(L, D_00649910[204 + i]);
    return 1;
}
