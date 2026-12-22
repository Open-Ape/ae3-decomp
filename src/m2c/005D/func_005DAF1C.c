#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378728(s32);                         /* extern */
M2C_UNK func_005DC0E8();                            /* extern */

void func_005DAF1C(void *arg0) {
    func_005DC0E8(arg0);
    func_00378728(M2C_FIELD(arg0, s32 *, 0x108));
}
