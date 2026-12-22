#include "common.h"
#include "m2c_macros.h"

void **func_0032D214();                             /* extern */
extern s128 D_006B99B0;

void **func_00108280(void) {
    void **temp_v0;
    void **var_t7;

    temp_v0 = func_0032D214();
    var_t7 = NULL;
    if (temp_v0 != NULL) {
        var_t7 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006B99B0);
    }
    return var_t7;
}
