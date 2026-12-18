#include "common.h"
#include "m2c_macros.h"

s32 func_0033C3B4(void *);

/* matching device: -fno-optimize-sibling-calls keeps the call and shared return. */
s32 func_003239E8(void *self)
{
    /* matching device: keep the index in t6 through both tests and the final lookup. */
    register u32 index asm("t6") = M2C_FIELD(self, u32 *, 0x10);
    s32 valid = index < 14;
    /* matching device: preserve the separate low-byte test of the unsigned comparison. */
    __asm__("" : "+r"(valid));
    if (!(valid & 0xFF) || M2C_FIELD(M2C_FIELD(self, void **, 4), u8 *, 0x851))
        return 0;
    void **table = M2C_FIELD(self, void ***, 0xC);
    return func_0033C3B4(table[index]);
}
