#include "common.h"
#include "m2c_macros.h"

u32 *func_0044E280();                            /* extern */
u32 *malloc(u32);                                   /* extern */

static inline s32 *placement(s32 *p) { return p; }

void func_004CF67C(s32 arg0, s32 *arg1) {
    s32 *var_s0;
    u32 *var_v0;

    var_s0 = arg1;
    var_v0 = malloc(0xCU);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xCU);
block_2:
    {
        s32 *q = placement((s32 *)((u8 *)var_v0 + 8));
        if (q == NULL) {
            goto block_4;
        }
        *q = *var_s0;
    }
block_4:
    return;
}
