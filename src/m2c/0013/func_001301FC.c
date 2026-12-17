#include "common.h"

typedef struct { s128 a, b; } E;
extern E D_0072F700[];
s32 *func_002716BC(void);
s32 func_003713F8(void *, const E *);

s32 func_001301FC(void) {
    /* matching device: keep the array index in s0. */
    register s32 i asm("s0");
    /* matching device: accumulate the successful lookups in s1. */
    register s32 n asm("s1");
    /* matching device: start the loop with the count in the result register. */
    register s32 count asm("v0") = 0;
    /* matching device: carry the initial count through v0 before entering the loop. */
    __asm__("" : "+r"(count));
    n = count;
    for (i = 0; i < 24; i++) {
        if ((u8)func_003713F8(func_002716BC(), &D_0072F700[i])) {
            n++;
        }
    }

    return n;
}
