#include "common.h"
#include "m2c_macros.h"

s32 func_0028A31C();                             /* extern */
M2C_UNK func_0028A7E8();           /* extern */
M2C_UNK func_0035E788();                     /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_003F7D58();                         /* extern */

void func_00318E7C(void *arg0) {
    s32 *temp_t7;
    s32 temp_v0;
    s32 var_s1;

    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        temp_v0 = func_0028A31C();
        var_s1 = 0;
        if ((M2C_FIELD(arg0, s32 *, 0x50) * 2) > 0) {
            do {
                temp_t7 = (var_s1 * 4) + M2C_FIELD(arg0, s32 *, 0x38);
                var_s1 += 1;
                func_0028A7E8(temp_v0, *temp_t7, 0);
            } while (var_s1 < (M2C_FIELD(arg0, s32 *, 0x50) * 2));
        }
        if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
            func_003F7D58(M2C_FIELD(arg0, s32 *, 0x24));
            func_0035E788(0);
        }
        func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x1C));
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
