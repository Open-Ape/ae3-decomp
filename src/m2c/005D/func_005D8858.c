#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();                         /* extern */

void func_005D8858(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if ((((s32) (M2C_FIELD(arg0, s32 *, 8) - temp_a0) >> 4) * 0xB6DB6DB7) != 0) {
        func_001015D0(temp_a0);
    }
}
