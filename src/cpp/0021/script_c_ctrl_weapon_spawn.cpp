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
Key Octaword_fromText(const char *);
extern char D_006E2D30[], D_006E2D40[], D_006E2D48[];
Key script_getNameOr(void *, int, const char *, Key);
void lua_pushlightuserdata(void *, void *);
void *OrderWeaponSpawn_create(Options *);
extern char D_006E2D50[], D_006E2D60[], D_006E2D70[];

int script_c_ctrl_weapon_spawn(void *state)
{
    Options data;
    /* matching device: one expression keeps three separate result slots. */
    data.first = Octaword_fromText(D_006E2D30),
    data.second = Octaword_fromText(D_006E2D40),
    data.third = Octaword_fromText(D_006E2D48);
    data.first = script_getNameOr(state, 2, D_006E2D50, data.first);
    data.second = script_getNameOr(state, 2, D_006E2D60, data.second);
    data.third = script_getNameOr(state, 2, D_006E2D70, data.third);
    lua_pushlightuserdata(state, OrderWeaponSpawn_create(&data));
    return 1;
}
}
