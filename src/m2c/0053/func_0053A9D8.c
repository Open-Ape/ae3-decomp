#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */

void func_0053A9D8(void **arg0) {
    void *var_v0;

    *arg0 = NULL;
    var_v0 = func_00101584(0x18);
    if (var_v0 == NULL) {
        var_v0 = func_0044E280(0x18);
    }
    *arg0 = var_v0;
}
