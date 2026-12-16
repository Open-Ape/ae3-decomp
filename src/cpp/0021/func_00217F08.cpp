#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

extern "C" {
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key);
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void lua_pushlightuserdata(void *, void *);
void *func_00373174(const Key &, int, const Key &, f32);
extern char D_006E0AB8[];
extern char D_006E2AE0[];
extern char D_006E2AF0[];
extern char D_006E2AF8[];

int func_00217F08(void *state)
{
    f32 one = 1.0f;
    int count = (int)func_0020D9C8(state, 2, D_006E2AE0, one);
    Key first = func_0020D70C(state, 2, D_006E0AB8, 0);
    f32 scale = func_0020D9C8(state, 2, D_006E2AF0, one);
    Key second = func_0020D70C(state, 2, D_006E2AF8, 0);
    /* matching device: preserve argument preparation order. */
    const Key *key = &first;
    register int n asm("a1") = count;
    lua_pushlightuserdata(state, func_00373174(*key, n, second, scale));
    return 1;
}
}
