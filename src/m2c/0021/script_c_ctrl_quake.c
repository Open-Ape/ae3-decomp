#include "common.h"

typedef struct { u128 q[2]; } Name;
extern char D_006E2B20[];
void script_getNameOr(Name *, void *, s32, char *, Name *);
void *OrderQuake_create(Name *);
void lua_pushlightuserdata(void *, void *);

s32 script_c_ctrl_quake(void *L) {
    Name b, a, c;
    a.q[0] = 0;
    a.q[1] = 0;
    b.q[0] = 0;
    b.q[1] = 0;
    c.q[0] = 0;
    c.q[1] = 0;
    script_getNameOr(&a, L, 2, D_006E2B20, &c);
    b = a;
    lua_pushlightuserdata(L, OrderQuake_create(&b));
    return 1;
}
