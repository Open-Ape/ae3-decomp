#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00444B3C(s32);                         /* static */
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

void func_00445474(s32);
void func_00444E40(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_00445474(arg0 - 0x124);
#else
    func_00444B3C(arg0 - 0x10);
#endif
}
