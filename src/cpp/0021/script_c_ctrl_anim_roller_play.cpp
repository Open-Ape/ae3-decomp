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
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void lua_pushlightuserdata(void *, void *);
void *OrderAnimRollerPlay_create(const Key &, int, const Key &, f32);
extern char D_006E0AB8[];
extern char D_006E2AE0[];
extern char D_006E2AF0[];
extern char D_006E2AF8[];

int script_c_ctrl_anim_roller_play(void *state)
{
    f32 one = 1.0f;
    int count = (int)script_getNumber(state, 2, D_006E2AE0, one);
    Key first = script_getName(state, 2, D_006E0AB8, 0);
    f32 scale = script_getNumber(state, 2, D_006E2AF0, one);
    Key second = script_getName(state, 2, D_006E2AF8, 0);
    /* matching device: preserve argument preparation order. */
    const Key *key = &first;
    register int n asm("a1") = count;
    lua_pushlightuserdata(state, OrderAnimRollerPlay_create(*key, n, second, scale));
    return 1;
}
}
