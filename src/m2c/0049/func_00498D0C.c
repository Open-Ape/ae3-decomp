#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(s32, M2C_UNK *, s32);         /* extern */
extern M2C_UNK D_006C6588;

s32 func_00498D0C(void *arg0, s32 arg1) {
    sprintf(arg1, &D_006C6588, *M2C_FIELD(arg0, s32 **, 8));
    return arg1;
}
