#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00444A24(s32);                         /* extern */

void func_00444A84(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_00444A24(arg0 - 0x12C);
#else
    func_00444A24(arg0 - 8);
#endif
}
