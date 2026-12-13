#include "common.h"
#include "m2c_macros.h"

M2C_UNK GetRomName();                               /* extern */
extern M2C_UNK D_0069A4D0;

s32 func_003C4AE8(void) {
    if (M2C_FIELD(&D_0069A4D0, s8 *, 0) == 0) {
        GetRomName();
    }
    return M2C_FIELD(&D_0069A4D0, s8 *, 4) == 0x54;
}
