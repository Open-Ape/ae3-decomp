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
Key func_0035AB88(const char *);
extern char D_006E2D30[], D_006E2D40[], D_006E2D48[];
Key func_0020D7F4(void *, int, const char *, Key);
void lua_pushlightuserdata(void *, void *);
void *func_003735C4(Options *);
extern char D_006E2D50[], D_006E2D60[], D_006E2D70[];

int func_00218D38(void *state)
{
    Options data;
    /* matching device: one expression keeps three separate result slots. */
    data.first = func_0035AB88(D_006E2D30),
    data.second = func_0035AB88(D_006E2D40),
    data.third = func_0035AB88(D_006E2D48);
    data.first = func_0020D7F4(state, 2, D_006E2D50, data.first);
    data.second = func_0020D7F4(state, 2, D_006E2D60, data.second);
    data.third = func_0020D7F4(state, 2, D_006E2D70, data.third);
    lua_pushlightuserdata(state, func_003735C4(&data));
    return 1;
}
}
