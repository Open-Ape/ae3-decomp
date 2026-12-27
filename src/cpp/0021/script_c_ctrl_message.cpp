#include "common.h"

struct Key {
    s128 low, high;

    Key() : low(0), high(0) {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void *OrderMessage_create(const Key &, const Key &, const Key &, u8, const Key &);
void lua_pushlightuserdata(void *, void *);
extern char D_006E2B80[];
extern char D_006E2D88[];
extern char D_006E2D90[];
extern char D_006E2DA0[];

int script_c_ctrl_message(void *state, u8 flag)
{
    Key a = script_getName(state, 2, D_006E2D88, 0);
    Key b = script_getName(state, 2, D_006E2D90, 0);
    Key c = script_getNameOr(state, 2, D_006E2B80, Key());
    Key d = script_getNameOr(state, 2, D_006E2DA0, Key());
    lua_pushlightuserdata(state, OrderMessage_create(a, b, c, flag, d));
    return 1;
}
}
