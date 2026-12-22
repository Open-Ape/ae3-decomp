#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceCdInit(M2C_UNK);                     /* extern */
M2C_UNK func_00439240();                            /* extern */
s32 sceSifResetIop(M2C_UNK *, M2C_UNK);              /* extern */
s32 sceSifSyncIop();                                /* extern */
extern M2C_UNK D_006DB2C0;

s32 func_001D9A4C(void) {
    sceCdInit(0);
    func_00439240();
    do {

    } while (sceSifResetIop(&D_006DB2C0, 0) == 0);
    do {

    } while (sceSifSyncIop() == 0);
    return 1;
}
