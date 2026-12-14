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
Key func_0020D7F4(void *, int, const char *, Key);
void lua_pushlightuserdata(void *, void *);
void *func_003739D4(Options *);
extern char D_006E2E58[], D_006E1648[], D_006E2E48[];

int func_002196F0(void *state)
{
    Options data;
    data.first = data.second = data.third = Key(0);
    data.first = func_0020D7F4(state, 2, D_006E2E58, data.first);
    data.second = func_0020D7F4(state, 2, D_006E1648, data.second);
    data.third = func_0020D7F4(state, 2, D_006E2E48, data.third);
    lua_pushlightuserdata(state, func_003739D4(&data));
    return 1;
}
}
