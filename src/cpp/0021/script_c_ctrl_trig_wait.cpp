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
Name script_getName(void *, int, const char *, const char *);
u8 script_getFlag(void *, int, const char *, u8);
void *OrderTrigWait_create(Key, u8);
void lua_pushlightuserdata(void *, void *);
extern char D_006E0AB8[];
extern char D_006E2D80[];

int script_c_ctrl_trig_wait(void *L)
{
    u8 flag = script_getFlag(L, 2, D_006E2D80, 1);
    lua_pushlightuserdata(L, OrderTrigWait_create(script_getName(L, 2, D_006E0AB8, 0), flag));
    return 1;
}
}
