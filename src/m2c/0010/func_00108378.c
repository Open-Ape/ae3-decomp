#include "common.h"
#include "m2c_macros.h"

void **func_00108280(void);                             /* extern */

s32 func_00108378(s128 arg0) {
    s32 var_t7;
    void **temp_v0;

    temp_v0 = func_00108280();
    var_t7 = 0;
    if (temp_v0 != NULL) {
        var_t7 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 4)(temp_v0, arg0) & 0xFF;
    }
    return var_t7;
}
