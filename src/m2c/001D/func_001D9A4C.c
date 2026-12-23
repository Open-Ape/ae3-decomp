#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceCdInit(M2C_UNK);
M2C_UNK sceSifExitRpc();
s32 sceSifResetIop(M2C_UNK *, M2C_UNK);
s32 sceSifSyncIop();
extern M2C_UNK D_006DB2C0;

s32 func_001D9A4C(void) {
    sceCdInit(0);
    sceSifExitRpc();
    do {

    } while (sceSifResetIop(&D_006DB2C0, 0) == 0);
    do {

    } while (sceSifSyncIop() == 0);
    return 1;
}
