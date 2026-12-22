#include "common.h"

void func_00444190(s32);
void func_0044421C(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_00444190(arg0 - 0x128);
#else
    func_004441A8(arg0 - 0x10);
#endif
}
