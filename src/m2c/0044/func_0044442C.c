#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14(s32);                         /* extern */
M2C_UNK func_00444234(s32);                         /* extern */

void func_0044442C(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_0010CD14(arg0 + 0x1090);
#else
    func_00444234(arg0 - 0x10);
#endif
}
