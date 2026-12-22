#include "common.h"
#include "m2c_macros.h"

s32 func_0026B2C4(void *arg0) {
    s32 var_v0;
    void **temp_t7;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, void ***, 0x110);
    if (temp_t7 != NULL) {
        var_v0 = func_0026AD64(temp_t7);
    }
    return var_v0;
}
