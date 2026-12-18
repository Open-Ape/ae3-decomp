#include "common.h"

/* The two packed comparisons suggest a 32-byte key. */
typedef struct { u128 lo, hi; } Name;
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 Equal(u128 a, u128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 flag;
    Halves h = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)eq);
    u128 packed = (u128)h;
    u64 bits = packed;
    /* matching device: reduce the packed comparisons and keep t6 free until the branch. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(bits) : "t6");
    return flag;
}

static inline bool Same(const Name *a, const Name *b)
{
    return Equal(a->lo, b->lo) && Equal(a->hi, b->hi);
}

extern "C" {
s32 func_0029C084(u32);
s32 *func_002716BC(void);
Name *func_003714A0(Name *, s32 *, void *);
s32 strcmp(const char *, const char *);
extern const char *D_006924E8[];
extern const char D_006F25A0[];
extern Name D_006F2600, D_006F2620;
}

extern "C" s32 func_0029C104(u32 i)
{
    s32 result = 0;
    if (i < 27) {
        if (func_0029C084(i) && strcmp(D_006924E8[i], D_006F25A0)) {
            Name out, key, expected;
            s32 *table = func_002716BC();
            key = D_006F2600;
            func_003714A0(&out, table, &key);

            /* matching device: keep the base distinct from the upper quadword
             * and finish both loads before copying the key. */
            u128 low = D_006F2620.lo;
            u128 high;
            asm("lq %0,16(%2)" : "=&r"(high), "+r"(low) : "r"(&D_006F2620), "m"(D_006F2620.hi));
            expected.lo = low;
            expected.hi = high;

            /* matching device: prepare the success value in v0 beside the key loads. */
            register s32 success asm("v0") = 1;
            asm("" : "+r"(success));
            result = success;
            if (!Same(&out, &expected))
                result = 0;
        } else {
            result = 0;
        }
    }
    return result;
}
