/* matching device: -mvu0-use-vf1-vf31 enables the position subtraction. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
/* The two packed comparisons cover the same 32 bytes as the name constructor. */
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
u128 func_0037A948(void);
f32 func_004748AC(Vec, Vec);
extern const char D_0071B1D8[];

s32 func_006058FC(void *obj)
{
    /* matching device: keep the default result in v0. */
    register s32 result asm("v0") = 0;
    /* matching device: keep the receiver in s0 through the name lookup. */
    register void *self asm("s0") = obj;
    /* matching device: establish the default result before testing the count. */
    __asm__("" : "+r"(result), "+r"(self));
    if (M2C_FIELD(self, s32 *, 0x8B0) >= 3) {
        Name key = Octaword_fromText(D_0071B1D8);
        s32 same = 0;
        result = 1;
        /* matching device: compare each half with the packed EE equality helper. */
        if (EQ128(M2C_FIELD(self, s128 *, 0xE0), key.lo))
            same = EQ128(M2C_FIELD(self, s128 *, 0xF0), key.hi) != 0;
        if (!(same & 0xFF)) {
            /* matching device: retain the second result assignment in the flag test delay slot. */
            __asm__("" : "+r"(result));
            result = 1;
            if (M2C_FIELD(self, u8 *, 0x4F0) && M2C_FIELD(self, u8 *, 0x4F1)) {
                s128 pos = M2C_FIELD(self, s128 *, 0x30);
                Vec other = (Vec)func_0037A948();
                s128 delta = (s128)__builtin_mips5900_vsub(15, (Vec)pos, other, (Vec)pos);
                if (__builtin_sqrtf(func_004748AC((Vec)delta, (Vec)delta)) < 50.0f)
                    return 1;
                return 0;
            }
        }
    }
    return result;
}
