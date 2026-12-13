#include "common.h"
#include "m2c_macros.h"

s32 func_00271764();                                /* extern */
M2C_UNK func_0027651C(s32, M2C_UNK);                /* extern */
M2C_UNK func_00371424(s32, s32, M2C_UNK);           /* extern */

void func_00170140(void *arg0, s32 arg1) {
    s32 var_s1;
    void **temp_t7;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg1 & 0xFF;
    func_0027651C(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x44), 0);
    func_00371424(func_00271764(), M2C_FIELD(M2C_FIELD(var_s0, void **, 4), s32 *, 0x14) + 0x10, 1);
    temp_t7 = M2C_FIELD(M2C_FIELD(var_s0, void **, 4), void ***, 0x34);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    if (var_s1 != 0) {
        M2C_FIELD(M2C_FIELD(var_s0, void **, 4), s8 *, 0x838) = 0;
    }
}
