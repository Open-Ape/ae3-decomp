#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002398C8();                      /* extern */
M2C_UNK func_0036EDE8();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern s32 (*D_006AF100)(void *, s32);
extern s32 (*D_006AF178)(void *, s32);

void func_00244098(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        goto block_2;
    }
    return;
block_2:
    func_0036EDE8(M2C_FIELD(temp_s0, void **, 0));
    M2C_FIELD(temp_s0, void **, 0) = NULL;
    M2C_FIELD(temp_s0, s32 *, 4) = 0;
    M2C_FIELD(temp_s0, s32 *, 8) = 0;
    func_002398C8(temp_s0 + 0xC);
    func_0041A3B0(temp_s0);
    return;
}
