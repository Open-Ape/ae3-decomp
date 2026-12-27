#include "common.h"
#include "m2c_macros.h"

/* Removes all points of the skid mark; nothing calls it. */
void SkidMark_clear(void **arg0) {
    s32 *var_t6;
    s32 var_t5;
    void *temp_a0;

    temp_a0 = *arg0;
    M2C_FIELD(temp_a0, s8 *, 8) = 1;
    M2C_FIELD(temp_a0, s32 *, 4) = 0;
    if (M2C_FIELD(temp_a0, s32 *, 0) > 0) {
        var_t6 = M2C_FIELD(temp_a0, s32 **, 0x18);
        var_t5 = 0;
        do {
            *var_t6 = 0;
            var_t5 += 1;
            var_t6 += 1;
        } while (var_t5 < M2C_FIELD(temp_a0, s32 *, 0));
    }
}
