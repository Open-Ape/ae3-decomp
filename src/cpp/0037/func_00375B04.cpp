/* Looks a name up among the two trigger names. Neither the result nor the first argument is used. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* The mask is formed in C, and only its zero test needs the asm. */
static inline s32 Eq(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 mask = ~(u64)wide;
    s32 r;
    /* matching device: keep the zero test as one instruction on the full mask. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

struct Name {
    u128 v[2];
};

extern "C" {
extern s8 D_007450E8; /* guard of the names */
extern Name D_007450F0[2];
extern const char D_00718250[], D_00718260[]; /* "onDamage", "onTouch" */
void Octaword_fromText(Name *, const char *);
void func_00375B04(void *, Name);
}

static inline bool same(const Name &a, const Name &b)
{
    return Eq(a.v[0], b.v[0]) && Eq(a.v[1], b.v[1]);
}

void func_00375B04(void *, Name name)
{
    if (!D_007450E8) {
        Octaword_fromText(&D_007450F0[0], D_00718250);
        Octaword_fromText(&D_007450F0[1], D_00718260);
        D_007450E8 = 1;
    }
    for (s32 i = 0; i < 2; i++) {
        if (same(name, D_007450F0[i]))
            break;
    }
}
