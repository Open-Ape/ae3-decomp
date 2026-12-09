#include "common.h"
#include "placeholder.h"
#include "mmi.h"

extern s128 D_0071BDB0;

extern "C" s32 func_00607698(u8 *arg0, s128 arg1) {
    s32 var_2;

    var_2 = 0;
    if (EQ128(arg1, D_0071BDB0) != 0) {
        var_2 = FIELD(arg0, s32, 0xA0);
    }
    return var_2;
}
