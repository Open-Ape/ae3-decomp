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
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key);
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void *func_00373350(const Key &, const Key &, const Key &, u8, const Key &);
void lua_pushlightuserdata(void *, void *);
extern char D_006E2B80[];
extern char D_006E2D88[];
extern char D_006E2D90[];
extern char D_006E2DA0[];

int func_00218F24(void *state, u8 flag)
{
    Key a = func_0020D70C(state, 2, D_006E2D88, 0);
    Key b = func_0020D70C(state, 2, D_006E2D90, 0);
    Key c = func_0020D7F4(state, 2, D_006E2B80, Key());
    Key d = func_0020D7F4(state, 2, D_006E2DA0, Key());
    lua_pushlightuserdata(state, func_00373350(a, b, c, flag, d));
    return 1;
}
}
