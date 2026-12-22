#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(s32, M2C_UNK *, s32);         /* extern */
extern M2C_UNK D_006EF550;

s32 func_00522F5C(void *arg0, s32 arg1) {
    sprintf(arg1, &D_006EF550, M2C_FIELD(arg0, s32 *, 8));
    return arg1;
}
