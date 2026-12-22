#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DDB60();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_004C599C();                   /* extern */
M2C_UNK func_004C59CC();     /* extern */

void func_001DDF80(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;

    temp_s0 = M2C_FIELD(*arg0, M2C_UNK **, 0xC);
    if (temp_s0 != NULL) {
        func_001DDB60(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = *arg0;
    if (temp_s0_2 == NULL) {
        return;
    }
    func_004C59CC(M2C_FIELD(temp_s0_2, M2C_UNK **, 0), M2C_FIELD(temp_s0_2, s32 *, 4), 0);
    func_004C599C(temp_s0_2);
    func_0041A3B0(temp_s0_2);
}
