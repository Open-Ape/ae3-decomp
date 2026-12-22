#include "common.h"
#include "m2c_macros.h"

void (**func_00498AB8(M2C_UNK))();                  /* extern */
extern s32 D_006354CC;
extern u8 D_006354D0;
extern M2C_UNK D_006C5300;
extern M2C_UNK D_006C5310;
extern M2C_UNK D_006C5320;
extern M2C_UNK D_006C5330;
extern M2C_UNK D_006C5340;
extern M2C_UNK D_006C5350;

M2C_UNK *func_00118F2C(void) {
    if (D_006354CC != 0) {
        goto block_2;
    }
    return &D_006C5300;
block_2:
    if (D_006354CC != 1) {
        goto block_4;
    }
    return &D_006C5310;
block_4:
    if (D_006354CC != 2) {
        goto block_6;
    }
    return &D_006C5320;
block_6:
    if (D_006354D0 != 0) {
        goto block_13;
    }
    if (D_006354CC == 4) {
        goto block_12;
    }
    if (D_006354CC == 5) {
        goto block_12;
    }
    if (D_006354CC == 6) {
        goto block_12;
    }
    if (D_006354CC == 7) {
        goto block_12;
    }
    if (D_006354CC != 8) {
        goto block_14;
    }
block_12:
block_13:
    return &D_006C5330;
block_14:
    if (D_006354CC != 0xE) {
        goto block_16;
    }
    return &D_006C5350;
block_16:
    return &D_006C5340;
}
