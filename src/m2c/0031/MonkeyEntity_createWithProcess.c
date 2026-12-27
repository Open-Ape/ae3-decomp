#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
s32 monkey_isFree();
void *monkeyProfile_find();
void MonkeyEntity_construct();

s32 MonkeyEntity_createWithProcess(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 temp_v0;
    s32 var_v0;

    if (monkey_isFree(M2C_FIELD(monkeyProfile_find(arg0), s32 *, 0x3B8)) != 0) {
        temp_v0 = (s32)_Znwj(0x300);
        MonkeyEntity_construct(temp_v0, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        var_v0 = temp_v0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
