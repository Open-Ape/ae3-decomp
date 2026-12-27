#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* Names occupy two consecutive quadwords in the lookup result. */
struct Name {
    v4si v[2];
    Name() {}
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};

/* matching device: narrow the packed comparison through an integer of the same width. */
static inline s32 AllEqual(v8hi packed)
{
    __int128_t wide = (__int128_t)packed;
    u64 bits = wide;
    s32 result;
    /* matching device: test the inverted mask without a conditional move. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

extern const Name D_006DE100;
extern const Name D_006DE120;
extern "C" s32 getAreaValues(void) throw();
extern "C" Name Variables_getText(void *, Name) throw();

extern "C" s8 D_0073B210;
extern "C" Name D_0073B220;

/* The name of the place where the player comes into the area, or "player_default" if none was set. */
extern "C" const Name *area_getPlayerSpawnTag(void)
{
    /* The guard byte is initialized once. The following lookup refreshes the name on every call. */
    if (!D_0073B210)
        D_0073B210 = 1;
    Name &s = D_0073B220;
    void *table = (void *)getAreaValues();
    Name found = Variables_getText(table, D_006DE100);
    /* matching device: hold the first half in t6 until it has been copied. */
    register v4si carried asm("t6") = found.v[0];
    /* matching device: separate the two quadword loads. */
    asm("" : "+r"(carried));
    v4si a = carried;
    v4si b = found.v[1];
    s.v[0] = a;
    s.v[1] = b;

    v4si lower = __builtin_mips5900_pceqw(a, (v4si)(s128)0);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)lower);

    /* matching device: reuse t6 for the upper comparison mask. */
    register v4si upper asm("t6");
    /* matching device: compare against zero after the lower mask has been packed. */
    asm("pceqw %0,%1,$0" : "=r"(upper) : "r"(b), "r"(packed));
    /* matching device: keep the upper mask available for the conditional pack. */
    asm("" : "+r"(upper));
    s32 empty = 0;
    if (AllEqual(packed)) {
        v8hi high = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)upper);
        empty = AllEqual(high) != 0;
    }
    /* matching device: keep the final byte test separate from the second comparison. */
    asm("" : "+r"(empty));
    if (empty & 0xFF)
        return &D_006DE120;
    return &s;
}
