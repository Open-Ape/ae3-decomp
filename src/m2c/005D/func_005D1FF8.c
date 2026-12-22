#include "common.h"
#include "m2c_macros.h"

void **func_0020B150();           /* extern */
extern s128 D_007176B0;

u8 func_005D1FF8(void *arg0) {
    u8 var_s0;
    void **temp_v0;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = 0;
    temp_v0 = func_0020B150(arg0 + 0x50);
    if (temp_v0 != NULL) {
        var_s0 = M2C_FIELD(var_s1, u8 *, 0x70);
        var_s0 ^= M2C_FIELD(M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_007176B0), u8 *, 4);
        var_s0 = var_s0 == 0;
    }
    return var_s0;
}
