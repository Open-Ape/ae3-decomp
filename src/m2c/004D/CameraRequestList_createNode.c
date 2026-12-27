#include "common.h"
#include "m2c_macros.h"

s32 *malloc_alloc_oom_malloc();
s32 *malloc(s32);

/* Makes a list node that holds one request of a camera. */
s32 *CameraRequestList_createNode(s32 arg0, s32 *arg1) {
    s32 *var_s0;
    s32 *var_v0;

    var_s0 = arg1;
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = malloc_alloc_oom_malloc(0xC);
block_2:
    {
        s32 *q = (s32 *)((u8 *)var_v0 + 8);
        if (q != NULL) {
            *q = *var_s0;
        }
    }
    return var_v0;
}
