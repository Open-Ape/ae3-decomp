#include "common.h"
#include "mmi.h"

extern s128 *func_00221680(void);

/* matching device: disable the first scheduling pass to preserve the packed loads. */
s32 func_002216C0(s128 *self)
{
    s128 *key = func_00221680();
    s32 same = 0;
    /* matching device: leave a0 unavailable for the short-circuit comparison. */
    asm("" : "+r"(key) : : "a0");
    if (EQ128(self[1], key[0]))
        same = EQ128(self[2], key[1]) != 0;
    return same & 0xFF;
}
