#include "common.h"
#include "m2c_macros.h"

s32 malloc(M2C_UNK);
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();

void __register_frame_table(s32 arg0) {
    __register_frame_info_table(arg0, malloc(0x20));
}
