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

f32 script_getNumber(void *, int, const char *, f32);
void lua_pushlightuserdata(void *, void *);
void *OrderAnimReplay_create(const Key &, int, const Key &, f32, f32);
extern char D_006E0AB8[];
extern char D_006E0AF0[];
extern char D_006E2AE0[];
extern char D_006E2AF0[];
extern char D_006E2AF8[];

int script_c_ctrl_anim_replay(void *state)
{
    f32 one = 1.0f;
    int count = (int)script_getNumber(state, 2, D_006E2AE0, one);
    /* matching device: preserve the zero default in f21 across the key lookup. */
    register f32 zero asm("$f21") = 0.0f;

    Key first = script_getName(state, 2, D_006E0AB8, 0);
    f32 scale = script_getNumber(state, 2, D_006E2AF0, one);
    f32 offset = script_getNumber(state, 2, D_006E0AF0, zero);
    Key second = script_getName(state, 2, D_006E2AF8, 0);
    /* matching device: constrain the lifetime of scale. */
    __asm__("" : "+f"(scale));
    lua_pushlightuserdata(state, OrderAnimReplay_create(first, count, second, scale, offset));
    return 1;
}
}
