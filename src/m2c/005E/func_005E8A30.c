#include "common.h"
#include "m2c_macros.h"

s32 func_0037E060(void *, M2C_UNK *);               /* extern */
extern M2C_UNK D_007195D0;
extern M2C_UNK D_007195E0;

void func_005E8A30(void *arg0) {
    u8 temp_t6;

    temp_t6 = M2C_FIELD(arg0, u8 *, 0x8A0);
    if (temp_t6 == 0) {
        if (func_0037E060(arg0 + 0x8A4, &D_007195D0) != 0) {
            M2C_FIELD(arg0, u8 *, 0x8A0) = 1U;
        }
    } else if (temp_t6 == 1) {
        if (func_0037E060(arg0 + 0x8A4, &D_007195E0) != 0) {
            M2C_FIELD(arg0, u8 *, 0x8A0) = 0U;
        }
    }
}
