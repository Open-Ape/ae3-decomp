#include "common.h"
extern u8 playerStatus[];
f32 lua_tonumber(void *, int);
void lua_pushboolean(void *, int);
int script_get_capture_flag(void *L)
{
    int i = (int)lua_tonumber(L, 1);
    lua_pushboolean(L, playerStatus[204 + i]);
    return 1;
}
