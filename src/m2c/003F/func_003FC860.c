#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003F9158();  /* extern */
s32 *func_00403410();                            /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
s32 func_00403808();                        /* static */
extern s32 (*D_0072C610)(void *, s32, s32, s32);

s32 func_003FC860(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = DIntr();
    temp_v0 = func_00403410(arg0);
    if (((u32) (M2C_FIELD(temp_v0, s32 *, 0) - 3) < 2U) && (func_00403808(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0)) {
        func_003F9158(M2C_FIELD(temp_v0, s32 *, 0x10), 0x80, 0, 0);
        func_003F9158(M2C_FIELD(temp_v0, s32 *, 0x10), 0x10, 0, 0);
        M2C_FIELD(temp_v0, s32 *, 0) = M2C_FIELD(temp_v0, s32 *, 4);
    }
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
    return 0;
}
