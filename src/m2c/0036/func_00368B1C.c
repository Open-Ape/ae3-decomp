#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036843C();                            /* extern */

void func_00368B1C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x5010;
    M2C_FIELD(arg0, s32 *, 4) = 0x1E0000;
    func_0036843C(arg0);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}
