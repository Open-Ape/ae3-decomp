#include "common.h"
#include "mmi.h"

extern s128 D_006CFC20;
extern s128 D_006CFC30;
extern s128 D_006CFC40;
extern "C" s32 func_001B46B4(s32, s128);

extern "C" s32 EnemyEntity_zak_zou_nrm_query(s32 arg0, s128 arg1) {
    s32 var_2;

    var_2 = arg0 + 0x58;
    if (EQ128(arg1, D_006CFC20) == 0) {
        var_2 = arg0 + 0x5C;
        if (EQ128(arg1, D_006CFC30) == 0) {
            var_2 = arg0 + 0x64;
            if (EQ128(arg1, D_006CFC40) == 0) {
                return func_001B46B4(arg0 + 0xB0, arg1);
            }
        }
    }
    return var_2;
}
