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
Key Octaword_fromText(const char *);
Key script_getNameOr(void *, int, const char *, Key);
void *OrderOnDamage_create(const Key &);
void lua_pushlightuserdata(void *, void *);

s32 script_c_ctrl_onDamage(void *L)
{
    Key name;
    Key k;
    name = Octaword_fromText(D_006E2B10);
    k = script_getNameOr(L, 2, D_006E1648, k);
    lua_pushlightuserdata(L, OrderOnDamage_create(name));
    return 1;
}
}
