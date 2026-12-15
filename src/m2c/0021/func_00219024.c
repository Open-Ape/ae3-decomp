#include "common.h"

typedef struct { u128 q[2]; } Name;
extern char D_006E2D88[], D_006E2D90[];
void func_0020D70C(Name *, void *, s32, char *, s32);
void *func_003733D4(Name *, Name *);
void lua_pushlightuserdata(void *, void *);

s32 func_00219024(void *L) {
    Name a, b;
    func_0020D70C(&a, L, 2, D_006E2D88, 0);
    func_0020D70C(&b, L, 2, D_006E2D90, 0);
    lua_pushlightuserdata(L, func_003733D4(&a, &b));
    return 1;
}
