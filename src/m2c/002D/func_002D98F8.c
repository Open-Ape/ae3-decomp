#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E474(s32);                         /* extern */
extern void *D_00693D20;

void func_002D98F8(void) {
    s32 temp_t7;
    void *temp_s0;

    temp_s0 = D_00693D20;
    if (temp_s0 != NULL) {
        temp_t7 = M2C_FIELD(temp_s0, s32 *, 0x1DC);
        if (temp_t7 != -1) {
            func_0035E474(temp_t7);
            M2C_FIELD(temp_s0, s32 *, 0x1DC) = -1;
        }
    }
}
