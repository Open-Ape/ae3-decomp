#include "common.h"
#include "placeholder.h"

extern s32 D_002D62EC;
extern s32 D_002D64D8;
extern "C" u8 *_Znwj(s32);
extern "C" s32 func_002C5E84(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 func_002D6784(u8 *);
extern "C" s32 func_0054F430(u8 *);

extern "C" u8 *func_002D6D38(s32 arg0) {
    u8 *temp_2;
    u8 *var_14;

    temp_2 = _Znwj(0x150);
    func_0054F430(temp_2);
    func_002C5E84(arg0, temp_2, 0, &D_002D62EC, &D_002D64D8);
    if (temp_2 != 0) {
        FIELD(temp_2, s32, 0xEC) = arg0;
        if (func_002D6784(temp_2) < 0) {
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
