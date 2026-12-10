#include "common.h"
#include "placeholder.h"

extern "C" u8 **func_00108280__00108378(...) __asm__("func_00108280");

extern "C" s32 func_00108378(s128 arg0) {
    s32 var_15;
    u8 **temp_2;

    temp_2 = func_00108280__00108378();
    var_15 = 0;
    if (temp_2 != 0) {
        var_15 = FIELD(*temp_2, __typeof__(s32 (*)(u8 **, s128)), 4)(temp_2, arg0) & 0xFF;
    }
    return var_15;
}
