#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14(s32);                         /* extern */

void func_00444190(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_0010CD14(arg0 + 0x1110);
#else
    func_00444168(arg0 - 0x10);
#endif
}
