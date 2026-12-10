#include "common.h"
#include "placeholder.h"

extern "C" s32 func_004D2D98(void *);
extern "C" s32 func_004D31F8(s32, s32, s128, s128, s32, s32, f32);
extern "C" s32 func_004D33BC(s32, s32, s32, f32);
extern "C" s32 func_004D37DC(void *);

extern "C" void func_004D2DF4(u8 *arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5, s32 arg6, f32 fparg0) {
    s32 temp_15;
    s32 temp_2;
    s32 var_18;

    var_18 = 0;
    if (arg5 > 0) {
loop_1:
        if (func_004D37DC(arg0) < 0x20) {
            temp_2 = func_004D2D98(arg0);
            if (temp_2 != 0) {
                func_004D31F8(temp_2, arg1, arg2, arg3, arg4, arg6, fparg0);
                temp_15 = FIELD(arg0, s32, 0x58);
                if (temp_15 != 0) {
                    func_004D33BC(temp_2, temp_15, 0, FIELD(arg0, f32, 0x5C));
                }
                var_18 += 1;
                if (var_18 < arg5) {
                    goto loop_1;
                }
            }
        }
    }
}
