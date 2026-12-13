#include "common.h"
#include "m2c_macros.h"

extern u32 D_00630284;
extern u8 D_006302A4;
extern s8 D_00635548;
extern s32 D_0072DCD4;

void func_0010DCD8(void) {
    s32 var_t7;

    D_0072DCD4 += 1;
    if (D_00630284 != 0) {
        D_00635548 = 1;
    }
    switch (D_00630284) {
    case 0:
    case 1:
        if (D_006302A4 == 1) {
block_5:
            D_00635548 = 0;
        }
        break;
    case 2:
        var_t7 = D_0072DCD4 & 1;
block_8:
        if (var_t7 == 0) {
            goto block_5;
        }
        break;
    case 3:
        var_t7 = D_0072DCD4 & 3;
        goto block_8;
    case 4:
        var_t7 = D_0072DCD4 & 7;
        goto block_8;
    case 5:
        var_t7 = D_0072DCD4 & 0xF;
        goto block_8;
    case 6:
        var_t7 = D_0072DCD4 & 0x1F;
        goto block_8;
    case 7:
    default:
        break;
    }
    D_006302A4 = 0;
}
