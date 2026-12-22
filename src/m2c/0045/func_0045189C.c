#include "common.h"
#include "m2c_macros.h"

M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);   /* extern */
extern M2C_UNK D_006BA398;

M2C_UNK *func_0045189C(void *arg0, M2C_UNK *arg1) {
    sprintf(arg1, &D_006BA398, M2C_FIELD(arg0, s32 *, 0x38));
    return arg1;
}
