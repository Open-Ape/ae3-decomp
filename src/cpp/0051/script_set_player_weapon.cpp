#include "common.h"

extern "C" const char *lua_tostring(void *, s32);
extern "C" int strcmp(const char *, const char *);
extern "C" char D_006ECC10[];
extern "C" char D_006ECC18[];
extern "C" char D_006ECC20[];
extern "C" void func_00266CF4(s32);

extern "C" s32 script_set_player_weapon(void *L)
{
    const char *s = lua_tostring(L, 1);
    if (strcmp(s, D_006ECC10) == 0) {
        func_00266CF4(0);
    } else if (strcmp(s, D_006ECC18) == 0) {
        func_00266CF4(1);
    } else if (strcmp(s, D_006ECC20) == 0) {
        func_00266CF4(2);
    } else {
        func_00266CF4(3);
    }
    return 0;
}
