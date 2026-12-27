/* Push 1 if the configured name matches the expected one, or 0 otherwise. */
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
    bool operator==(const Name &o) const { return sameNameAsm2(a, o.a) && sameNameAsm2(b, o.b); }
};

struct lua_State;

extern "C" {
extern Name D_006E2F90;
extern Name D_006E2FB0;
s32 *getGameValues(void) throw();
Name Variables_getText(s32 *x, const Name &n) throw();
void lua_pushnumber(lua_State *L, f32 n);
s32 script_get_game_round(lua_State *L);
}

s32 script_get_game_round(lua_State *L)
{
    Name r = Variables_getText(getGameValues(), Name(D_006E2F90));
    Name k;
    const Name *base = &D_006E2FB0;
    /* matching device: pin the two halves in t6 and t5 and load the upper half last. */
    register u128 lo asm("t6") = D_006E2FB0.a;
    register u128 hi asm("t5") = *(const volatile u128 *)&base->b;
    /* matching device: keep the key address live through the upper load. */
    asm("" : "+r"(hi), "+r"(base));
    k.a = lo;
    k.b = hi;
    lua_pushnumber(L, r == k ? 1.0f : 0.0f);
    return 1;
}
