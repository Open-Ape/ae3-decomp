#include "common.h"
#include "m2c_macros.h"

f32 func_00362FE4();                             /* extern */
extern u8 D_006354FB;
extern s32 *D_006477E8;

f32 func_002031EC(void) {
    s32 *temp_s0;

    temp_s0 = D_006477E8;
    if (M2C_FIELD(temp_s0, s32 *, 0) != 1) {
        if (D_006354FB == 0) {
            M2C_FIELD(temp_s0, f32 *, 0x44) = func_00362FE4(M2C_FIELD(temp_s0, s32 *, 0x40));
        }
    }
    return M2C_FIELD(D_006477E8, f32 *, 0x44);
}
