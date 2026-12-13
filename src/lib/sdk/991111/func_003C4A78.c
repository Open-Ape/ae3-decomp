#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceClose(s32);                              /* extern */
s32 sceOpen(M2C_UNK *, M2C_UNK);                    /* extern */
M2C_UNK sceRead(s32, s8 *, M2C_UNK);                /* extern */
extern s8 D_0069A4D0;
extern M2C_UNK D_00721830;

s8 *func_003C4A78(void) {
    s32 temp_v0;

    if (D_0069A4D0 == 0) {
        temp_v0 = sceOpen(&D_00721830, 1);
        if (temp_v0 >= 0) {
            sceRead(temp_v0, &D_0069A4D0, 0xE);
            sceClose(temp_v0);
        }
    }
    return &D_0069A4D0;
}
