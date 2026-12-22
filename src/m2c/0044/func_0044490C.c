#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14(s32);                         /* extern */

void func_0044549C(s32);
void func_0044490C(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_0044549C(arg0 - 0x124);
#else
    func_0010CD14(arg0 + 0x1140);
#endif
}
