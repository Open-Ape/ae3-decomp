#include "common.h"
#include "placeholder.h"

extern "C" s32 func_002834A0(s32, s128, s32, s128, s128, s128, s128);

extern "C" void func_0027E43C(u8 *arg0, s32 arg1) {
    func_002834A0(arg1, FIELD(arg0, s128, 0x40), FIELD(arg0, s32, 0x70), FIELD(arg0, s128, 0x10), FIELD(arg0, s128, 0x30), FIELD(arg0, s128, 0x50), FIELD(arg0, s128, 0x60));
}
