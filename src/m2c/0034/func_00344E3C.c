#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033C35C();             /* extern */
extern s32 D_00697CF0;

void func_00344E3C(void *arg0, void *arg1) {
    void *temp_t7;
    void *var_s0;

    M2C_FIELD(arg0, void **, 0x2E4) = arg1;
    var_s0 = arg0;
    func_0033C35C(arg1, 1);
    temp_t7 = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x2E4), void **, 4);
    M2C_FIELD(temp_t7, s32 *, 0xC) = (s32) D_00697CF0;
    M2C_FIELD(var_s0, void **, 0x2E8) = M2C_FIELD(temp_t7, void **, 0);
    return;
}
