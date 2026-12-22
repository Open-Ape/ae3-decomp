#include "common.h"

void func_004454A4(s32);
void func_004448F4(s32 arg0) {
#ifdef VERSION_SCPS_15096
    func_004454A4(arg0 - 0x124);
#else
    func_004446C0(arg0 - 0x10);
#endif
}
