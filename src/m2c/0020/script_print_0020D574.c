#include "common.h"

typedef struct SHandle SHandle;
SHandle *func_001E11E8(const char *);
s32 func_003704E8(s32);
void func_001E0D74(void *, const char *, ...);
s32 lua_gettop(void *);
s32 lua_isnumber(void *, s32);
s32 lua_isstring(void *, s32);
s32 lua_type(void *, s32);
s32 lua_toboolean(void *, s32);
f32 lua_tonumber(void *, s32);
const char *lua_tostring(void *, s32);
const void *lua_topointer(void *, s32);
double fptodp(f32);
extern char D_006E0A50[], D_006E0A58[], D_006E0A60[], D_006E0A68[], D_006E0A70[], D_006E0A78[];

s32 script_print_0020D574(void *state)
{
    s32 n = lua_gettop(state);
    s32 i;
    for (i = 1; i <= n; ++i) {
        void *sink;
        if (lua_isnumber(state, i)) {
            sink = (void *)func_003704E8((s32)func_001E11E8(D_006E0A50));
            func_001E0D74(sink, D_006E0A58, fptodp(lua_tonumber(state, i)));
        } else if (lua_isstring(state, i)) {
            sink = (void *)func_003704E8((s32)func_001E11E8(D_006E0A50));
            func_001E0D74(sink, D_006E0A60, lua_tostring(state, i));
        } else if (lua_type(state, i) == 1) {
            sink = (void *)func_003704E8((s32)func_001E11E8(D_006E0A50));
            func_001E0D74(sink, lua_toboolean(state, i) ? D_006E0A68 : D_006E0A70);
        } else {
            sink = (void *)func_003704E8((s32)func_001E11E8(D_006E0A50));
            func_001E0D74(sink, D_006E0A78, lua_topointer(state, i));
        }
    }
    return 0;
}
