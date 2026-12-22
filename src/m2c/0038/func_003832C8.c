#include "common.h"
#include "m2c_macros.h"

s32 func_003831B0();                                /* extern */
extern s32 *D_006999F8;

void func_003832C8(void) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006999F8, s32 *, 0) + 1;
    M2C_FIELD(D_006999F8, s32 *, 0) = temp_t7;
    if (temp_t7 > 0) {
        if (func_003831B0() != 0) {
            M2C_FIELD(D_006999F8, s32 *, 4) = (s32) (M2C_FIELD(D_006999F8, s32 *, 4) + 1);
        } else {
            M2C_FIELD(D_006999F8, s32 *, 4) = 0;
        }
    }
}
