#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs)
    {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

extern "C" {
extern char D_006E2B10[];
extern char D_006E1648[];
Key func_0035AB88(const char *);
Key func_0020D7F4(void *, int, const char *, Key);
void *func_0037381C(const Key &);
void lua_pushlightuserdata(void *, void *);

s32 func_00217FE4(void *L)
{
    Key name;
    Key k;
    name = func_0035AB88(D_006E2B10);
    k = func_0020D7F4(L, 2, D_006E1648, k);
    lua_pushlightuserdata(L, func_0037381C(name));
    return 1;
}
}
