#include "common.h"

/* Declared weak: retail annuls the load in the branch delay slot, which this compiler does only for a symbol
 * that may be absent. */
extern void *D_006A3320 __attribute__((weak));
extern void *func_0041B800(u32 n);

void *func_004D259C(void)
{
    if (D_006A3320 == 0) {
        D_006A3320 = func_0041B800(1);
    }
    return D_006A3320;
}
