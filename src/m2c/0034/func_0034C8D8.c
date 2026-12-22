#include "common.h"
#include "m2c_macros.h"
void func_0020AF68();
extern f32 D_00697004;
#ifdef VERSION_SCPS_15096
extern f32 D_0069700C;
#endif
extern void *D_00697C34;

void func_0034C8D8(s32 arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    if (D_00697C34 != NULL) {
        if (temp_a1 != 0) {
            func_0020AF68(D_00697C34);
        } else {
            if ((M2C_FIELD(D_00697C34, s32 *, 0x110) <= 0) && (M2C_FIELD(D_00697C34, _Bool *, 0x10D) == 0)) {
                M2C_FIELD(D_00697C34, _Bool *, 0x10D) = 1U;
                if (M2C_FIELD(D_00697C34, f32 *, 0x104) > 0.2f) {
                    M2C_FIELD(D_00697C34, f32 *, 0x104) = 0.2f;
                }
#ifdef VERSION_SCPS_15096
                /* matching device: the volatile reads keep the object behind the rate. */
                f32 step = D_00697004;
                f32 rate = *(volatile f32 *)&D_0069700C;
                M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(D_00697C34, void *volatile *, 0x5C), void **, 8), void **, 0x148), f32 *, 0x30) = step * 44.0f / rate;
#else
                M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(D_00697C34, void **, 0x5C), void **, 8), void **, 0x148), f32 *, 0x30) = (f32) (D_00697004 * 44.0f);
#endif
                M2C_FIELD(D_00697C34, f32 *, 0x6C) = (f32) M2C_FIELD(D_00697C34, f32 *, 0x104);
                /* matching device: preserve the order of the two float stores. */
                M2C_FIELD(D_00697C34, volatile f32 *, 0x74) = 2.0f;
                M2C_FIELD(D_00697C34, volatile f32 *, 0x70) = 4.0f;
            }
            M2C_FIELD(D_00697C34, s8 *, 0x10E) = 1;
        }
    }
}
