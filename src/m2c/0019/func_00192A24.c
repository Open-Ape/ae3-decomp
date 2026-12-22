#include "common.h"
#include "m2c_macros.h"

s32 func_00275FF8(s32);                             /* extern */

s32 func_00192A24(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x3FC) = 0;
    func_0018BFA4(arg0 + 0x904, func_00275FF8(M2C_FIELD(arg0, s32 *, 0x2C)));
    return 0;
}
