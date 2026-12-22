#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0044496C(s32);                         /* extern */

void func_00444A0C(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_0044496C(arg0 - 0x12C);
#else
    func_0044496C(arg0 - 8);
#endif
}
