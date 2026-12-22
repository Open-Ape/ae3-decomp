#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */

s32 func_00328D10(void *arg0) {
    s32 temp_t6;
    s32 var_v0;

    temp_t6 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x840);
    var_v0 = 0;
    if ((temp_t6 == 0xE) || (temp_t6 == 0x11) || (temp_t6 == 0x15) || (temp_t6 == 0x16) || (temp_t6 == 7) || (temp_t6 == 0xA) || (temp_t6 == 1) || (temp_t6 == 0x22)) {
        var_v0 = 1;
    }
    return var_v0;
}
