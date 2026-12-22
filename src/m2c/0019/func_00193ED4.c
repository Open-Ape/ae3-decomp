#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018BD84(void *, M2C_UNK);             /* extern */
M2C_UNK func_00276F68(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_00732E40;

void func_00193ED4(s32 arg0, s32 arg1, void *arg2) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg2, void **, 0x3C);
    M2C_FIELD(temp_a0, s8 *, 0xCC) = 0;
    func_00276F68(temp_a0, &D_00732E40, 0, 0);
    func_0018BD84(arg2, 7);
}
