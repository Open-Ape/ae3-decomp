#include "common.h"
#include "m2c_macros.h"

u32 func_003447D4();                             /* extern */
M2C_UNK sprintf(void *, M2C_UNK *, M2C_UNK *);      /* extern */
extern M2C_UNK D_0070E080;

void *func_00333760(void *arg0, s32 arg1) {
    s128 temp_t7;

    temp_t7 = M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
    M2C_FIELD(arg0, s128 *, 0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    sprintf(arg0, &D_0070E080, func_00332708(func_003447D4(arg1)));
    return arg0;
}
