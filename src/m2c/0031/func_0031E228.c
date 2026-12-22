#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s64))(M2C_UNK);               /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */

void func_0031E228(void *arg0, f32 fparg0) {
    if (M2C_FIELD(arg0, s32 *, 0x8C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x23C) = 0;
        M2C_FIELD(arg0, f32 *, 0x24C) = fparg0;
        M2C_FIELD(arg0, f32 *, 0x254) = fparg0;
        M2C_FIELD(arg0, s32 *, 0x240) = 0;
        M2C_FIELD(arg0, f32 *, 0x250) = fparg0;
    }
}
