#include "common.h"
#include "placeholder.h"

extern s32 func_002CB424;
extern s32 func_002CB920__002CC128 __asm__("func_002CB920");
extern "C" s32 func_002CBC74(void *);
extern "C" s32 func_0042B320(void *, s32, s32);
extern "C" u8 *_Znwj(s32);
extern "C" s32 func_002C5E84(s32, u8 *, s32, s32 *, s32 *);

extern "C" u8 *func_002CC128(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x1a8);
    func_0042B320(temp_2, 0, 0x1a8);
    func_002C5E84(arg0, temp_2, 0, &func_002CB424, &func_002CB920__002CC128);
    if ((temp_2 != 0) && (func_002CBC74(temp_2) < 0)) {
        var_14 = FIELD(temp_2, u8 *, 8);
        FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
        if (var_14 != 0) {
            FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
            var_14 = FIELD(var_14, u8 *, 8);
            goto loop_3;
        }
    }
    return temp_2;
}
