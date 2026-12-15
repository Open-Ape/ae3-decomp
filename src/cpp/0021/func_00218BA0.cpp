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
extern char D_006E2D08[];
extern char D_006E2D10[];
extern char D_006E0AB8[];
Key func_0020D70C(void *, int, const char *, const char *);
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void *func_00373638(const Key &, u8, s32);
void lua_pushlightuserdata(void *, void *);

s32 func_00218BA0(void *L)
{
    s32 n = (s32)func_0020D9C8(L, 2, D_006E2D08, 0.0f);
    Key k;
    k = func_0020D70C(L, 2, D_006E0AB8, 0);
    lua_pushlightuserdata(L, func_00373638(k, func_0020D8FC(L, 2, D_006E2D10, 0), n));
    return 1;
}
}
