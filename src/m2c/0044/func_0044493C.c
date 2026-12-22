#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14(s32);                         /* extern */

void func_0044548C(s32);
void func_0044493C(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_0044548C(arg0 - 0x124);
#else
    func_0010CD14(arg0 + 0x10C0);
#endif
}
