#include "common.h"
#include "placeholder.h"

extern u8 *D_00693A1C;
extern "C" u8 *_Znwj(s32);
extern s32 func_002C2964;
extern s32 func_002C29E4;
extern "C" s32 func_002C2F48(u8 *);
extern "C" s32 func_002C5E84(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 func_0042B320(u8 *, s32, s32);

extern "C" u8 *func_002C3218(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x2C0);
    func_0042B320(temp_2, 0, 0x2C0);
    func_002C5E84(arg0, temp_2, 0, &func_002C2964, &func_002C29E4);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0x29C) = arg0;
        FIELD(temp_2, s32, 0x2BC) = arg3;
        FIELD(temp_2, s32, 0x2B4) = arg1;
        FIELD(temp_2, s32, 0x2B8) = arg2;
        if (func_002C2F48(temp_2) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
        D_00693A1C = temp_2;
    }
    return temp_2;
}
