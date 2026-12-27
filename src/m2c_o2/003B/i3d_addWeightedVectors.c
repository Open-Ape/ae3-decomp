#include "common.h"
#include "m2c_macros.h"

/* Adds an array of vectors, multiplied by a weight, to a sum; used to mix the vertex values of several shapes. */
void i3d_addWeightedVectors(void *arg0, u32 arg1, s32 arg2, f32 fparg0) {
    u32 temp_t5;
    u32 var_t6;
    void *var_a0;

    var_a0 = arg0;
    temp_t5 = arg1 + (arg2 * 0x10);
    var_t6 = arg1;
    if (arg1 < temp_t5) {
        do {
            var_t6 += 0x10;
            M2C_FIELD(var_a0, f32 *, 0) = (f32) (M2C_FIELD(var_a0, f32 *, 0) + (M2C_FIELD(arg1, f32 *, 0) * fparg0));
            M2C_FIELD(var_a0, f32 *, 4) = (f32) (M2C_FIELD(var_a0, f32 *, 4) + (M2C_FIELD(arg1, f32 *, 4) * fparg0));
            M2C_FIELD(var_a0, f32 *, 8) = (f32) (M2C_FIELD(var_a0, f32 *, 8) + (M2C_FIELD(arg1, f32 *, 8) * fparg0));
            M2C_FIELD(var_a0, f32 *, 0xC) = (f32) (M2C_FIELD(var_a0, f32 *, 0xC) + (M2C_FIELD(arg1, f32 *, 0xC) * fparg0));
            var_a0 += 0x10;
        } while (var_t6 < temp_t5);
    }
}
