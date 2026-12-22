#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32, s32);    /* extern */
extern M2C_UNK D_006EF490;
extern M2C_UNK D_007726C8;
extern s32 D_00772728[];

M2C_UNK *func_002907B4(void) {
    sprintf(&D_007726C8, &D_006EF490, D_00772728[0], D_00772728[5]);
    return &D_007726C8;
}
