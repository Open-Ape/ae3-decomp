#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
s32 func_00316F6C();
void *func_003177D0();
void MonkeyEntity_construct();

s32 func_00315ADC(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 temp_v0;
    s32 var_v0;

    if (func_00316F6C(M2C_FIELD(func_003177D0(arg0), s32 *, 0x3B8)) != 0) {
        temp_v0 = (s32)_Znwj(0x300);
        MonkeyEntity_construct(temp_v0, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        var_v0 = temp_v0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
