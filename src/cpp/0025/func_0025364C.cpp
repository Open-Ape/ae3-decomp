#include "common.h"
#include "placeholder.h"

extern "C" s32 func_003B45E8(s32, s32, s32, u8 *, s32);

extern "C" s32 func_0025364C(u8 *arg0, s32 arg1) {
    func_003B45E8(arg1, FIELD(arg0, s32, 4), 0, arg0 + 0x40, 0);
    return 1;
}
