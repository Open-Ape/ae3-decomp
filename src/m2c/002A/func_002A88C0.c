#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038DA38(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0038DAC8(s32, s32, M2C_UNK);           /* extern */
s32 func_0038E408(void *, const char *);                             /* extern */

void func_002A88C0(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = arg2 & 0xFF;
    temp_v0 = func_0038E408(M2C_FIELD(arg0, s32 *, 0x88), arg1);
    if (temp_v0 >= 0) {
        if (temp_s1 != 0) {
            func_0038DA38(M2C_FIELD(arg0, s32 *, 0x88), temp_v0, 4);
        } else {
            func_0038DAC8(M2C_FIELD(arg0, s32 *, 0x88), temp_v0, 4);
        }
        if (temp_s1 != 0) {
            M2C_FIELD(arg0, s8 *, 0x25) = 1;
        }
    }
}
