#include "common.h"
#include "m2c_macros.h"

s32 func_00370AE4(u8 *, const u8 *, void *);                             /* extern */

void func_00371640(void *arg0, const u8 *arg1, void *arg2) {
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_v0;

    temp_v0 = func_00370AE4(M2C_FIELD(arg0, s32 *, 4), arg1, arg2);
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    temp_t6 = temp_t7 + temp_v0;
    if (temp_t7 != 0) {
        M2C_FIELD(arg0, s32 *, 4) = temp_t6;
    }
    M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) + temp_v0);
}
