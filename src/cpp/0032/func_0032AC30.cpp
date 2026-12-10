#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_0070C780;

extern "C" s32 func_0032AC30(u8 *arg0, s128 arg1, u8 *arg2) {
    if (EQ128(arg1, D_0070C780) != 0) {
        FIELD(arg2, s128, 0) = (s128) FIELD(arg0, s128, 0x340);
        FIELD(arg2, s128, 0x10) = (s128) FIELD(arg0, s128, 0x350);
        FIELD(arg2, s128, 0x20) = (s128) FIELD(arg0, s128, 0x360);
        FIELD(arg2, s128, 0x30) = (s128) FIELD(arg0, s128, 0x370);
        return 1;
    }
    return 0;
}
