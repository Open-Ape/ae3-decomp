#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_00717EC0;

extern "C" s32 func_005D552C(u8 *arg0, s128 arg1, u8 *arg2) {
    if (EQ128(arg1, D_00717EC0) != 0) {
        FIELD(arg2, s128, 0) = (s128) FIELD(arg0, s128, 0x1E0);
        FIELD(arg2, s128, 0x10) = (s128) FIELD(arg0, s128, 0x1F0);
        FIELD(arg2, s128, 0x20) = (s128) FIELD(arg0, s128, 0x200);
        FIELD(arg2, s128, 0x30) = (s128) FIELD(arg0, s128, 0x210);
        return 1;
    }
    return 0;
}
