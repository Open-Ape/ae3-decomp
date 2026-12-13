#include "common.h"
#include "m2c_macros.h"

u8 *func_0029157C();                                /* extern */

void func_002AF028(void *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = func_0029157C();
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, f32 *, 8) = 240.0f;
    *temp_v0 += arg1;
}
