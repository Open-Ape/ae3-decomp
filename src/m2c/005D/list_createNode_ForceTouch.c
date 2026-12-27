#include "common.h"
#include "m2c_macros.h"

void *malloc(s32);
M2C_UNK **malloc_alloc_oom_malloc();

/* Makes the list node for the number of a segment that the player has touched. */
s32 *list_createNode_ForceTouch(s32 arg0, s32 *arg1) {
    M2C_UNK *var_v0;
    s32 *var_s0;
    s32 *p;

    var_s0 = arg1;
    var_v0 = malloc(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = malloc_alloc_oom_malloc(0xC);
block_2:
    p = (s32 *)((u8 *)var_v0 + 8);
    if (p == NULL) {
        goto block_4;
    }
    *p = *var_s0;
block_4:
    return var_v0;
}
