#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003FBCE8(s32, s32, s32, s32);          /* extern */
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

s32 func_004027E8(u64 arg0) {
    if (arg0 != 0) {
        func_003FBCE8(0x1C, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), 0);
    }
    return 0;
}
