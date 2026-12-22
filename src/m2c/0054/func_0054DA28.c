#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK memset();    /* extern */

/* Fields that sit lower in the Japanese class; named after their offset in the other versions. */
#ifdef VERSION_SCPS_15096
enum { FIELD_620 = 0x61C, FIELD_624 = 0x620, FIELD_628 = 0x624 };
#else
enum { FIELD_620 = 0x620, FIELD_624 = 0x624, FIELD_628 = 0x628 };
#endif

void func_0054DA28(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, s32 *, FIELD_624) = -1;
    M2C_FIELD(arg0, s32 *, 0x5E4) = 0;
    memset(arg0 + 0x640, 0, 0x280);
    temp_t7 = M2C_FIELD(arg0, s32 *, FIELD_620);
    if (temp_t7 != 0) {
        func_0036EDE8(temp_t7);
        M2C_FIELD(arg0, s32 *, FIELD_620) = 0;
    }
    if (!(func_0037052C(M2C_FIELD(arg0, s32 *, FIELD_628)) & 0xFF)) {
        return;
    }
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, FIELD_628)));
}
