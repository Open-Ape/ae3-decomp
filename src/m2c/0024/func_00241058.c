#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036F150(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */

void func_00241058(void **arg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x14);
    func_0036F150(temp_v0, 0x70, 0x20, 0);
    *arg0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
}
