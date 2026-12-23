#include "common.h"

typedef struct { u8 pad[0xC]; s32 fC; f32 f10; } G;
extern G D_00649910;
extern char D_006E2FD8[];
const char *lua_tostring(s32, s32);
s32 strcmp(const char *, const char *);

s32 script_tweak_playinfo(s32 L) {
    G *g = &D_00649910;
    if (strcmp(lua_tostring(L, 1), D_006E2FD8) == 0) {
        g->fC = 1;
        g->f10 = 30.0f;
    }
    return 0;
}
