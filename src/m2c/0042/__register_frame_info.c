#include "common.h"
#include "m2c_macros.h"

M2C_UNK __register_frame_info_bases();

void __register_frame_info(s32 a0, s32 a1) {
    __register_frame_info_bases(a0, a1, 0, 0);
}
