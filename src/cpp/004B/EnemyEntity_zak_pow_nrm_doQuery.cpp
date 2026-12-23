#include "common.h"
#include "mmi.h"

extern s128 D_006CFC30;
extern s128 D_006CFC50;
extern "C" s32 func_0019E878(s32, s128);

extern "C" s32 EnemyEntity_zak_pow_nrm_doQuery(s32 arg0, s128 arg1) {
    s32 var_2;

    var_2 = arg0 + 0x68;
    if (EQ128(arg1, D_006CFC50) == 0) {
        var_2 = arg0 + 0x6C;
        if (EQ128(arg1, D_006CFC30) == 0) {
            return func_0019E878(arg0 + 0xB0, arg1);
        }
    }
    return var_2;
}
