#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378678();                         /* extern */
f32 func_005D64BC();                      /* static */

void func_005D5DD4(void *arg0) {
    func_00378678(M2C_FIELD(arg0, s32 *, 0x264));
    if (M2C_FIELD(arg0, s32 *, 0x330) == 1) {
        M2C_FIELD(arg0, f32 *, 0x334) = func_005D64BC(arg0);
    }
    func_005D64BC(arg0);
}
