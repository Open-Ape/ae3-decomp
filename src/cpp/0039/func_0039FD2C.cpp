#include "common.h"
#include "placeholder.h"

extern "C" s32 func_0036252C(void *, s128, s32, s32, s32, s32, s32, f32);
extern "C" s32 func_0037052C(s32);

extern "C" void func_0039FD2C(u8 *arg0, s128 arg1, f32 fparg0) {
    if ((FIELD(arg0, u8, 0x20) == 0) || !(func_0037052C(FIELD(arg0, s32, 0x24)) & 0xFF)) {
        FIELD(arg0, s32, 0x24) = func_0036252C(arg0, arg1, 0x40, 0x40, 0, 0, 0, fparg0);
    }
}
