#include "common.h"
#include "placeholder.h"

extern s32 D_002C14AC;
extern s32 D_002C1874;
extern u8 *D_00693A18;
extern "C" u8 *_Znwj(s32);
extern "C" s32 func_002C1C9C(u8 *, s32);
extern "C" s32 func_002C5E84(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 func_0042B320(u8 *, s32, s32);

extern "C" u8 *func_002C204C(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x1B0);
    func_0042B320(temp_2, 0, 0x1B0);
    func_002C5E84(arg0, temp_2, 0, &D_002C14AC, &D_002C1874);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0x180) = arg0;
        FIELD(temp_2, s32, 0x1AC) = arg2;
        if (func_002C1C9C(temp_2, arg1) < 0) {
            var_14 = FIELD(temp_2, u8 *, 8);
            FIELD(temp_2, s32, 0x10) = (s32) (FIELD(temp_2, s32, 0x10) | 6);
loop_3:
            if (var_14 != 0) {
                FIELD(var_14, s32, 0x10) = (s32) (FIELD(var_14, s32, 0x10) | 6);
                var_14 = FIELD(var_14, u8 *, 8);
                goto loop_3;
            }
        }
        D_00693A18 = temp_2;
    }
    return temp_2;
}
