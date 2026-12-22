#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern M2C_UNK (*D_006B46F8)(void *, M2C_UNK);
extern s128 D_00715AD0;

void *func_005BD168(void) {
    void **temp_v0;
    void *var_t7;

    temp_v0 = func_00221644();
    var_t7 = NULL;
    if (temp_v0 != NULL) {
        var_t7 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_00715AD0);
    }
    return var_t7;
}
