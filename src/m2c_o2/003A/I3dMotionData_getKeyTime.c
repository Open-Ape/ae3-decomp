#include "common.h"
#include "m2c_macros.h"
s32 I3dMotionData_checkMagic(void *);

/* Returns the time of one key of a track in the time unit of the motion file, or 0 for wrong indices. */
f32 I3dMotionData_getKeyTime(void *arg0, s32 arg1, s32 arg2) {
    u32 temp_s1;
    u32 temp_s2;
    void *temp_a1;

    temp_s1 = arg1 & 0xFFFF;
    temp_s2 = arg2 & 0xFFFF;
    if ((I3dMotionData_checkMagic(arg0) == 0) && (temp_s1 < (u16) M2C_FIELD(arg0, u16 *, 0x14))) {
        temp_a1 = (void *)((temp_s1 * 0xC) + M2C_FIELD(arg0, s32 *, 0x1C));
        if (temp_s2 < (u16) M2C_FIELD(temp_a1, u16 *, 6)) {
            u16 *indices = M2C_FIELD(temp_a1, u16 **, 8);
            return M2C_FIELD(arg0, f32 **, 0x24)[indices[M2C_FIELD(arg0, u16 *, 0x12) * temp_s2]];
        }
    }
    return 0.0f;
}
