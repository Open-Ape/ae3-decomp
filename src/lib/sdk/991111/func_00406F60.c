#include "common.h"
#include "m2c_macros.h"

M2C_UNK DeleteSema(s32);
extern s32 D_0069E330;
extern s32 D_00757E00;

s32 func_00406F60(void) {
    if (D_0069E330 == 0) {
        return 0;
    }
    D_0069E330 = 0;
    if (D_00757E00 >= 0) {
        DeleteSema(D_00757E00);
    }
    return 1;
}
