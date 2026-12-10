#include "common.h"
#include "placeholder.h"

extern "C" s32 func_001650E8(s32);

extern "C" f32 func_0049EED0(u8 *arg0) {
    return (f32) func_001650E8(*FIELD(arg0, s32 *, 0x38));
}
