#include "common.h"
#include "m2c_macros.h"
void I3dCurve_getVector(s32, void *, f32);

void I3dVertexCurves_addWeighted(void *arg0, void *arg1, f32 fparg0, f32 fparg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x10] __attribute__((aligned(16)));
    f32 var_f20;
    f32 var_f21;
    u8 *var_s1;
    s32 temp_a0;
    u8 *var_s2;
    void *temp_t6;
    void *var_s0;

    var_s0 = arg1;
    var_f21 = fparg0;
    var_f20 = fparg1;
    temp_t6 = M2C_FIELD(arg0, void **, 8);
    var_s1 = M2C_FIELD(temp_t6, u8 **, 8);
    var_s2 = var_s1 + ((M2C_FIELD(temp_t6, u32 *, 4) << 8) >> 4);
    do {
        temp_a0 = *(s32 *)var_s1;
        var_s1 += 0x10;
        I3dCurve_getVector(temp_a0, sp, var_f21);
        M2C_FIELD(var_s0, f32 *, 0) = (f32) (M2C_FIELD(var_s0, f32 *, 0) + (M2C_FIELD(sp, f32 *, 0x0) * var_f20));
        M2C_FIELD(var_s0, f32 *, 4) = (f32) (M2C_FIELD(var_s0, f32 *, 4) + (M2C_FIELD(sp, f32 *, 0x4) * var_f20));
        M2C_FIELD(var_s0, f32 *, 8) = (f32) (M2C_FIELD(var_s0, f32 *, 8) + (M2C_FIELD(sp, f32 *, 0x8) * var_f20));
        M2C_FIELD(var_s0, f32 *, 0xC) = (f32) (M2C_FIELD(var_s0, f32 *, 0xC) + (M2C_FIELD(sp, f32 *, 0xC) * var_f20));
        var_s0 += 0x10;
    } while (var_s1 != var_s2);
}
