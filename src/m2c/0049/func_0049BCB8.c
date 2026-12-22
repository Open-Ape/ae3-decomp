#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */

s32 *func_0049BCB8(s32 *p, u32 n, s32 *src) {
    for (; n != 0; n--) {
        *p = *src;
        p++;
    }
    return p;
}
