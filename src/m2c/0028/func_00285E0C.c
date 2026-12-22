#include "common.h"
#include "m2c_macros.h"

extern s8 D_0064F6F5;
extern M2C_UNK D_0064F700;
extern s32 D_00650B00;

void *func_00285E0C(void) {
    s32 temp_t5;
    void *temp_t6;

    temp_t5 = D_00650B00;
    if (temp_t5 < 0x40) {
        goto block_2;
    }
    D_0064F6F5 = 1;
    return NULL;
block_2:
    D_00650B00 = temp_t5 + 1;
    temp_t6 = (u8 *)&D_0064F700 + (temp_t5 * 0x50);
    M2C_FIELD(temp_t6, s32 *, 4) = 0;
    M2C_FIELD(temp_t6, s8 *, 0) = 1;
    return temp_t6;
}
