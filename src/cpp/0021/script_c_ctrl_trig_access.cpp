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
Key script_getName(void *, int, const char *, const char *);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void *OrderTrigAccess_create(const Key &, u8, s32);
void lua_pushlightuserdata(void *, void *);

s32 script_c_ctrl_trig_access(void *L)
{
    s32 n = (s32)script_getNumber(L, 2, D_006E2D08, 0.0f);
    Key k;
    k = script_getName(L, 2, D_006E0AB8, 0);
    lua_pushlightuserdata(L, OrderTrigAccess_create(k, script_getFlag(L, 2, D_006E2D10, 0), n));
    return 1;
}
}
