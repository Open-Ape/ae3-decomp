#include "common.h"

typedef int PackedWords __attribute__((vector_size(16)));

static inline bool Eq128(u128 a, u128 b)
{
    PackedWords t = __builtin_mips5900_pceqw((PackedWords)a, (PackedWords)b);
    typedef short v8hi __attribute__((vector_size(16)));
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

extern "C" {
extern u128 D_006C0840;
u8 func_00112264(void);
}

extern "C" void *boss_Specter_query(u8 *self, u128 key)
{
    if (Eq128(key, D_006C0840))
        return func_00112264() ? 0 : self + 0x124;
    return 0;
}
