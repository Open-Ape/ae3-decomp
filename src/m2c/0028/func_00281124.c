#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00279284(s32, s128);                   /* extern */
M2C_UNK func_002792DC(s32);                         /* extern */
M2C_UNK func_00279464(s32);                         /* extern */

void func_00281124(void *arg0, s128 arg1) {
    func_002792DC(M2C_FIELD(arg0, s32 *, 0x30));
    func_00279284(M2C_FIELD(arg0, s32 *, 0x30), arg1);
    func_00279464(M2C_FIELD(arg0, s32 *, 0x30));
}
