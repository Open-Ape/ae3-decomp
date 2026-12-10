#include "common.h"
#include "placeholder.h"

extern s32 D_002C4E5C;
extern s32 func_002C4CC0;
extern "C" s32 func_002C4EB8(void *, s32);
extern "C" u8 *_Znwj(s32);
extern "C" s32 func_002C5E84(s32, u8 *, s32, s32 *, s32 *);

extern "C" u8 *func_002C4FD8(s32 arg0, s128 arg1, s32 arg2) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x40);
    func_002C5E84(arg0, temp_2, 0, &func_002C4CC0, &D_002C4E5C);
    if (temp_2 != 0) {
        FIELD(temp_2, s128, 0x20) = arg1;
        if (func_002C4EB8(temp_2, arg2) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
    }
    return temp_2;
}
