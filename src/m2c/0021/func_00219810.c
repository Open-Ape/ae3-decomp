#include "common.h"

typedef struct lua_State lua_State;
const char *lua_tostring(lua_State *, s32);
s32 strcmp(const char *, const char *);

extern const char D_006E2E68[], D_006E2E78[], D_006E2E90[], D_006E2EA0[];
extern const char D_006E2EB0[], D_006E2EC0[], D_006E2ED0[], D_006E2740[];
extern const char D_006E2ED8[], D_006E2EE0[], D_006E2EF0[], D_006E2F08[];
extern const char D_006E2D88[], D_006E2F18[], D_006E2F28[], D_006E2F40[];
extern const char D_006E2F50[], D_006E2F60[], D_006E2B10[], D_006E2F68[];
extern const char D_006E2F70[];

s32 func_00218A20(lua_State *);
s32 func_00217F08(lua_State *);
s32 func_00218BA0(lua_State *);
s32 func_00218E9C(lua_State *);
s32 func_00218D38(lua_State *);
s32 func_00218C48(lua_State *);
s32 func_0021937C(lua_State *);
s32 func_002191D4(lua_State *);
s32 func_002190D8(lua_State *);
s32 func_00219454(lua_State *);
s32 func_002196F0(lua_State *);
s32 func_002195D0(lua_State *);
s32 func_00218F24(lua_State *, s32);
s32 func_002190A4(lua_State *);
s32 func_00219024(lua_State *);
s32 func_002186E4(lua_State *);
s32 func_00218104(lua_State *);
s32 func_00217FE4(lua_State *);
s32 func_00218CAC(lua_State *);
s32 func_00218084(lua_State *);

s32 func_00219810(lua_State *L)
{
    const char *command = lua_tostring(L, 1);

    if (!strcmp(command, D_006E2E68))
        return func_00218A20(L);
    if (!strcmp(command, D_006E2E78))
        return func_00217F08(L);
    if (!strcmp(command, D_006E2E90))
        return func_00218BA0(L);
    if (!strcmp(command, D_006E2EA0))
        return func_00218E9C(L);
    if (!strcmp(command, D_006E2EB0))
        return func_00218D38(L);
    if (!strcmp(command, D_006E2EC0))
        return func_00218C48(L);
    if (!strcmp(command, D_006E2ED0))
        return func_0021937C(L);
    if (!strcmp(command, D_006E2740))
        return func_002191D4(L);
    if (!strcmp(command, D_006E2ED8))
        return func_002190D8(L);
    if (!strcmp(command, D_006E2EE0))
        return func_00219454(L);
    if (!strcmp(command, D_006E2EF0))
        return func_002196F0(L);
    if (!strcmp(command, D_006E2F08))
        return func_002195D0(L);
    if (!strcmp(command, D_006E2D88))
        return func_00218F24(L, 0);
    if (!strcmp(command, D_006E2F18))
        return func_00218F24(L, 1);
    if (!strcmp(command, D_006E2F28))
        return func_002190A4(L);
    if (!strcmp(command, D_006E2F40))
        return func_00219024(L);
    if (!strcmp(command, D_006E2F50))
        return func_002186E4(L);
    if (!strcmp(command, D_006E2F60))
        return func_00218104(L);
    if (!strcmp(command, D_006E2B10))
        return func_00217FE4(L);
    if (!strcmp(command, D_006E2F68))
        return func_00218CAC(L);
    if (!strcmp(command, D_006E2F70))
        return func_00218084(L);
    return 1;
}
