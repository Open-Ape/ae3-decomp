#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_throw_out_of_range(M2C_UNK *);
extern M2C_UNK D_00729008;

/* Returns a pointer at the requested string position, allowing the end position and throwing out_of_range for anything
 * beyond it. */
void *string_M_check(void **arg0, u32 arg1) {
    void *var_v0;

    var_v0 = *arg0;
    if ((u32) M2C_FIELD(var_v0, u32 *, -0xC) < arg1) {
        std_throw_out_of_range(&D_00729008);
        var_v0 = *arg0;
    }
    return var_v0 + arg1;
}
