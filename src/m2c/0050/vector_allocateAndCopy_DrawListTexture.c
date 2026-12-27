#include "common.h"
#include "m2c_macros.h"

void *malloc(s32);
M2C_UNK memmove(void *, s32, s32);
void *malloc_alloc_oom_malloc(s32);

/* Allocates room for the given count and copies a range of texture numbers into it. */
void *vector_allocateAndCopy_DrawListTexture(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;
    void *var_s0;
    void *var_v0;

    temp_s0 = arg1 * 4;
    if (arg1 != 0) {
        var_v0 = malloc(temp_s0);
        if (var_v0 == NULL) {
            var_v0 = malloc_alloc_oom_malloc(temp_s0);
        }
        var_s0 = var_v0;
    } else {
        var_s0 = NULL;
    }
    memmove(var_s0, arg2, arg3 - arg2);
    return var_s0;
}
