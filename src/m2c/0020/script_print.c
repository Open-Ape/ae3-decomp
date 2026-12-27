#include "common.h"

typedef struct SHandle SHandle;
SHandle *scrollConsoles_find(const char *);
s32 SHandle_h2p(s32);
void ScrollConsole_print(void *, const char *, ...);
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

/* Script function print: writes each argument, number, text, true or false or pointer, to the log 'lua'. */
s32 script_print(void *state)
{
    s32 n = lua_gettop(state);
    s32 i;
    for (i = 1; i <= n; ++i) {
        void *sink;
        if (lua_isnumber(state, i)) {
            sink = (void *)SHandle_h2p((s32)scrollConsoles_find(D_006E0A50));
            ScrollConsole_print(sink, D_006E0A58, fptodp(lua_tonumber(state, i)));
        } else if (lua_isstring(state, i)) {
            sink = (void *)SHandle_h2p((s32)scrollConsoles_find(D_006E0A50));
            ScrollConsole_print(sink, D_006E0A60, lua_tostring(state, i));
        } else if (lua_type(state, i) == 1) {
            sink = (void *)SHandle_h2p((s32)scrollConsoles_find(D_006E0A50));
            ScrollConsole_print(sink, lua_toboolean(state, i) ? D_006E0A68 : D_006E0A70);
        } else {
            sink = (void *)SHandle_h2p((s32)scrollConsoles_find(D_006E0A50));
            ScrollConsole_print(sink, D_006E0A78, lua_topointer(state, i));
        }
    }
    return 0;
}
