#include "common.h"

extern "C" s32 _Znwj__002BFD48(s32) __asm__("_Znwj");
extern "C" s32 func_00544CBC(s32, s32, s32, s32, s32);
extern s32 D_006939D0;

extern "C" s32 func_002BFD48(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_2;
    s32 var_2;

    var_2 = 0;
    if (D_006939D0 < 0x11) {
        temp_2 = _Znwj__002BFD48(0x90);
        func_00544CBC(temp_2, arg0, arg1, arg2, arg3);
        var_2 = temp_2;
    }
    return var_2;
}
