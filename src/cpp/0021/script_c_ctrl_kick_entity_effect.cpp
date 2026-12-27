#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    explicit Key(s128 value) : low(value), high(value) {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

struct Options {
    Key first, second, third;
};

extern "C" {
Key script_getNameOr(void *, int, const char *, Key);
void lua_pushlightuserdata(void *, void *);
void *OrderKickEntityEffect_create(Options *);
extern char D_006E2E58[], D_006E1648[], D_006E2E48[];

int script_c_ctrl_kick_entity_effect(void *state)
{
    Options data;
    data.first = data.second = data.third = Key(0);
    data.first = script_getNameOr(state, 2, D_006E2E58, data.first);
    data.second = script_getNameOr(state, 2, D_006E1648, data.second);
    data.third = script_getNameOr(state, 2, D_006E2E48, data.third);
    lua_pushlightuserdata(state, OrderKickEntityEffect_create(&data));
    return 1;
}
}
