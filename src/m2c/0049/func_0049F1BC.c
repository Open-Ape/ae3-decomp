#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();                         /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */

void func_0049F1BC(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 2) != 0) {
        func_001015D0(temp_a0);
    }
}
