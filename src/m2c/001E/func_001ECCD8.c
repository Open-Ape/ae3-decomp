#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EC584();                            /* extern */
M2C_UNK func_001EC58C();                            /* extern */
M2C_UNK func_001EC654();                            /* extern */
M2C_UNK func_001EC884();                            /* extern */
M2C_UNK func_001EC974();                            /* extern */
M2C_UNK func_001ECA64();                            /* extern */
M2C_UNK func_001ECC24();                            /* extern */

void func_001ECCD8(void **arg0) {
    u32 temp_t5;
    register void *temp_t7 __asm__("t7");

    temp_t7 = *arg0;
    temp_t5 = M2C_FIELD(temp_t7, u32 *, 0x30);
    M2C_FIELD(temp_t7, s32 *, 0x34) = (s32) (M2C_FIELD(temp_t7, s32 *, 0x34) + 1);
    switch (temp_t5) {
    case 0:
        func_001EC584();
        return;
    case 1:
        func_001EC654();
        return;
    case 2:
        func_001EC58C();
        return;
    case 3:
        func_001EC884();
        return;
    case 4:
        func_001ECA64();
        return;
    case 5:
        func_001EC974();
        return;
    case 6:
        func_001ECC24();
        return;
    default:
        return;
    }
}
