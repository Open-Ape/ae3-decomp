#include "common.h"
#include "placeholder.h"

extern "C" s32 func_00281C10(s32, s128, s32, s128, s128, s128, s128, f32);

extern "C" void func_0027E39C(u8 *arg0, s32 arg1) {
    func_00281C10(arg1, FIELD(arg0, s128, 0x40), FIELD(arg0, s32, 0x70), FIELD(arg0, s128, 0x10), FIELD(arg0, s128, 0x30), FIELD(arg0, s128, 0x50), FIELD(arg0, s128, 0x60), FIELD(arg0, f32, 0x74));
}
