#include "common.h"
#include "placeholder.h"

extern "C" s32 func_002821D4(s32, s32, s32, s128, s128);

extern "C" void func_0027E3D4(u8 *arg0, s32 arg1) {
    func_002821D4(arg1, FIELD(arg0, s32, 0x44), FIELD(arg0, s32, 0x40), FIELD(arg0, s128, 0x10), FIELD(arg0, s128, 0x30));
}
