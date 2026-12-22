#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D5A8(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */

void func_001C682C(void **arg0) {
    s32 temp_t7;
    void **temp_t7_2;
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        return;
    }
    temp_t7 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_t7 != 0) {
        temp_t7_2 = M2C_FIELD(temp_s0, void ***, 0x14);
        M2C_FIELD(*temp_t7_2, void (**)(void **, s32), 4)(temp_t7_2, temp_t7);
    }
    func_0036D5A8(temp_s0 + 0x10);
    func_0041A3B0(temp_s0);
}
