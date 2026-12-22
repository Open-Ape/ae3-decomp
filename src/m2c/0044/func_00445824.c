#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0044556C(s32);                         /* extern */
extern M2C_UNK (*D_006A3568)();

void func_00445510(s32);
void func_00445824(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_00445510(arg0 - 0x124);
#else
    func_0044556C(arg0 - 0x10);
#endif
}
