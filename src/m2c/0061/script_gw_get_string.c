#include "common.h"

typedef struct { s128 a, b; } Name;

const char *lua_tostring(void *, s32);
void lua_pushstring(void *, const char *);
Name Octaword_fromText(const char *);
void *func_002716BC(void);
/* declared void: the checked-in definition (src/m2c/0037/func_003714A0.c) returns ret; with that type the a0/a2 moves swap */
void func_003714A0(Name *ret, void *obj, void *key);

s32 script_gw_get_string(s32 unused, void *L)
{
    Name n;
    Name r;
    n = Octaword_fromText(lua_tostring(L, 1));
    func_003714A0(&r, func_002716BC(), &n);
    lua_pushstring(L, (const char *)&r);
    return 1;
}
