#include "common.h"
#include "m2c_macros.h"

s32 _Znwj(M2C_UNK);
s32 func_00112CC4();
M2C_UNK boss_Manager_006A49C0_construct(s32, s32);

s32 boss_Manager_006A49C0_create(s32 arg0) {
    s32 temp_v0;
    s32 var_v0;

    if (func_00112CC4() != 3) {
        temp_v0 = _Znwj(0x60);
        boss_Manager_006A49C0_construct(temp_v0, arg0);
        var_v0 = temp_v0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
