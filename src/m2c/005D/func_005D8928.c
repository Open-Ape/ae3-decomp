#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00375940();                         /* extern */
extern s128 D_00718220;

void func_005D8928(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x84) == 0) {
        func_00375940(M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s128), 8)(arg0, D_00718220));
        M2C_FIELD(var_s0, u8 *, 0x84) = 1U;
    }
}
