#include "common.h"
#include "m2c_macros.h"

/* Writes the inserted equal ribbon points into newly allocated memory when the list has to grow. */
void *vector_uninitializedFillN_RibbonSampleIterator(void *arg0, u32 arg1, void *arg2, s32 arg3) {
    u32 var_a1;
    void *var_v0;

    var_a1 = arg1;
    var_v0 = arg0;
loop_1:
    if (var_a1 != 0) {
        var_a1 -= 1;
        if (var_v0 != NULL) {
            M2C_FIELD(var_v0, s128 *, 0) = (s128) M2C_FIELD(arg2, s128 *, 0);
            M2C_FIELD(var_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
        }
        var_v0 += 0x20;
        goto loop_1;
    }
    return var_v0;
}
