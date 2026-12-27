#include "common.h"
#include "m2c_macros.h"

void (**filmSave_getInstance(M2C_UNK))();
extern s32 language_current;
extern u8 language_isEuropean;
extern M2C_UNK D_006C5300;
extern M2C_UNK D_006C5310;
extern M2C_UNK D_006C5320;
extern M2C_UNK D_006C5330;
extern M2C_UNK D_006C5340;
extern M2C_UNK D_006C5350;

/* Product code of the disc for the present language, with which the names of the films on the memory card begin. */
M2C_UNK *filmSave_getProductCode(void) {
    if (language_current != 0) {
        goto block_2;
    }
    return &D_006C5300;
block_2:
    if (language_current != 1) {
        goto block_4;
    }
    return &D_006C5310;
block_4:
    if (language_current != 2) {
        goto block_6;
    }
    return &D_006C5320;
block_6:
    if (language_isEuropean != 0) {
        goto block_13;
    }
    if (language_current == 4) {
        goto block_12;
    }
    if (language_current == 5) {
        goto block_12;
    }
    if (language_current == 6) {
        goto block_12;
    }
    if (language_current == 7) {
        goto block_12;
    }
    if (language_current != 8) {
        goto block_14;
    }
block_12:
block_13:
    return &D_006C5330;
block_14:
    if (language_current != 0xE) {
        goto block_16;
    }
    return &D_006C5350;
block_16:
    return &D_006C5340;
}
