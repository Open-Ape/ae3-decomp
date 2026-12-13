#include "common.h"
#include "m2c_macros.h"

s32 fptodp(f32);                                    /* extern */
M2C_UNK sprintf(s32, M2C_UNK *, s32);               /* extern */
extern M2C_UNK D_006BA248;

s32 func_0044F2A8(void *arg0, s32 arg1) {
    sprintf(arg1, &D_006BA248, fptodp(*M2C_FIELD(arg0, f32 **, 8)));
    return arg1;
}
