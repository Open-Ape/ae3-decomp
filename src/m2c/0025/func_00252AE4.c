#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);   /* extern */
extern M2C_UNK D_006493C8;
extern M2C_UNK D_006EB358;

void func_00252AE4(s32 arg0, s32 arg1) {
    sprintf(&D_006493C8, &D_006EB358, arg1);
}
