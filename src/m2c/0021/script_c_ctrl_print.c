#include "common.h"

extern char D_006E2D20[];

s32 lua_isstring(void *L, s32 idx);
const char *lua_tostring(void *L, s32 idx);
u32 strlen(const char *s);
void Octaword_fromText(void *out, const char *s);
void *OrderPrint_create(void *name);
void lua_pushlightuserdata(void *L, void *p);

s32 script_c_ctrl_print(void *L)
{
    u8 sp[0x20];

    if (lua_isstring(L, 2)) {
        const char *s = lua_tostring(L, 2);
        if (strlen(s) < 31) {
            Octaword_fromText(sp, s);
        } else {
            Octaword_fromText(sp, D_006E2D20);
        }
        lua_pushlightuserdata(L, OrderPrint_create(sp));
    }
    return 1;
}
