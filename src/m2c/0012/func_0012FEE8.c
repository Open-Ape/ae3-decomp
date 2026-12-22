#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, void *); /* extern */
extern M2C_UNK D_006C76A0;
extern M2C_UNK D_0072F3B8;

M2C_UNK *func_0012FEE8(s32 arg0, void *arg1) {
    sprintf(&D_0072F3B8, &D_006C76A0, arg1);
    return &D_0072F3B8;
}
