#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00444658(s32);                         /* extern */

void func_004454AC(s32);
void func_004446A8(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_004454AC(arg0 - 0x124);
#else
    func_00444658(arg0 - 0x10);
#endif
}
