#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003497A8();                /* extern */

struct S344BF0 { u8 pad[0x404]; void **arr[1]; };
u8 func_00344BF0(s32 arg0, s32 arg1) {
    s32 temp_a1;
    u8 var_v0;
    void ***temp_s0;
    void **temp_t7;

    var_v0 = 0;
    temp_a1 = arg0 + 0x404;
    temp_s0 = (void ***)((arg1 << 2) + temp_a1);
    temp_t7 = *temp_s0;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        *temp_s0 = NULL;
        func_003497A8(arg0 + 0x3D0, 0x10);
        var_v0 = 1;
    }
    return var_v0;
}
