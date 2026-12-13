#include "common.h"
#include "m2c_macros.h"

f32 func_0034522C(void *);
extern f32 D_00635484;
extern void *D_00697174;

void func_00592BE8(void *arg0) {
    s32 temp_t7;

    if (D_00697174 != NULL) {
        if ((M2C_FIELD(arg0, u8 *, 0x84) != 0) && (func_0034522C(M2C_FIELD(arg0, void **, 4)) > 0.9f)) {
            temp_t7 = M2C_FIELD(arg0, s32 *, 0x80) - 1;
            M2C_FIELD(arg0, s32 *, 0x80) = temp_t7;
            if (temp_t7 == 0) {
                M2C_FIELD(D_00697174, s8 *, 0x3CB) = 1;
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x80) = (s32) (D_00635484 * 8.499998f * 0.016666666f);
        }
    }
}
