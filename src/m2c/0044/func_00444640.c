#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00444444(s32);                         /* extern */

void func_004454B4(s32);
void func_00444640(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_004454B4(arg0 - 0x124);
#else
    func_00444444(arg0 - 0x10);
#endif
}
