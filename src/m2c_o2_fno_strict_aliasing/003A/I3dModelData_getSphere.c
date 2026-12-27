/* matching device: -O2 -fno-strict-aliasing for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"

/* Returns the center and the radius of the sphere around a model, as stored in its file. */
s32 I3dModelData_getSphere(void *arg0, void *arg1, f32 *arg2) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x10);
    *arg2 = M2C_FIELD(temp_t6, f32 *, 0xC);
    M2C_FIELD(arg1, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) 1.0f;
    return 0;
}
