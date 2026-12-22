#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_005D8858(void *);                      /* extern */
M2C_UNK func_005D88A8(s32, s32, M2C_UNK);           /* extern */

void func_00375A20(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        return;
    }
    func_005D88A8(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
    func_005D8858(temp_s0);
    func_0041A3B0(temp_s0);
}
