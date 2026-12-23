#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(M2C_UNK);
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();

void __register_frame(s32 *arg0) {
    if (*arg0 != 0) {
        __register_frame_info(arg0, func_00101584(0x20));
    }
}
