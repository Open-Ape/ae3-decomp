/* Push 1 if the configured name matches the expected one, or 0 otherwise. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    /* matching device: nor/sltiu all-ones test */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct lua_State;

extern "C" {
extern Name D_006E2F90;
extern Name D_006E2FB0;
s32 *func_002716BC(void) throw();
Name func_003714A0(s32 *x, const Name &n) throw();
void lua_pushnumber(lua_State *L, f32 n);
s32 script_get_game_round(lua_State *L);
}

s32 script_get_game_round(lua_State *L)
{
    Name r = func_003714A0(func_002716BC(), Name(D_006E2F90));
    Name k;
    const Name *base = &D_006E2FB0;
    /* matching device: pin the two halves in t6 and t5 and load the upper half last. */
    register v4si lo asm("t6") = D_006E2FB0.a;
    register v4si hi asm("t5") = *(const volatile v4si *)&base->b;
    /* matching device: keep the key address live through the upper load. */
    asm("" : "+r"(hi), "+r"(base));
    k.a = lo;
    k.b = hi;
    lua_pushnumber(L, r == k ? 1.0f : 0.0f);
    return 1;
}
