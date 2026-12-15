#include "common.h"

struct Name {
    s128 low, high;
};

struct Key {
    s128 low, high;

    Key(const Name &n) { low = n.low; high = n.high; }
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
};

extern "C" {
Name func_0020D70C(void *, int, const char *, const char *);
u8 func_0020D8FC(void *, int, const char *, u8);
void *func_00373494(Key, u8);
void lua_pushlightuserdata(void *, void *);
extern char D_006E0AB8[];
extern char D_006E2D80[];

int func_00218E9C(void *L)
{
    u8 flag = func_0020D8FC(L, 2, D_006E2D80, 1);
    lua_pushlightuserdata(L, func_00373494(func_0020D70C(L, 2, D_006E0AB8, 0), flag));
    return 1;
}
}
