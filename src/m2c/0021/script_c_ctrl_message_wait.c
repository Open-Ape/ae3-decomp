#include "common.h"

typedef struct { u128 q[2]; } Name;
extern char D_006E2D88[], D_006E2D90[];
void script_getName(Name *, void *, s32, char *, s32);
void *OrderMessageWait_create(Name *, Name *);
void lua_pushlightuserdata(void *, void *);

s32 script_c_ctrl_message_wait(void *L) {
    Name a, b;
    script_getName(&a, L, 2, D_006E2D88, 0);
    script_getName(&b, L, 2, D_006E2D90, 0);
    lua_pushlightuserdata(L, OrderMessageWait_create(&a, &b));
    return 1;
}
