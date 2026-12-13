#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(s32);                                /* extern */
M2C_UNK func_0030FC4C(s32);                         /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B1498;

void func_00571D0C(void *arg0) {
    s32 var_s0;
    void **temp_t7;
    void *var_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1498;
    var_s1 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0x60) != 0) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x64);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        var_s0 = M2C_FIELD(var_s1, s32 *, 0x60);
        if (var_s0 != 0) {
            func_0030FC4C(var_s0);
            _ZdlPv(var_s0);
        }
    }
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006A2E98;
}
