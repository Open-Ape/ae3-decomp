#include "common.h"
#include "m2c_macros.h"

void *func_00101584(M2C_UNK);                       /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */

void func_004CD304(void **arg0) {
    void *var_v0;

    *arg0 = NULL;
    var_v0 = func_00101584(0x24);
    if (var_v0 == NULL) {
        var_v0 = func_0044E280(0x24);
    }
    *arg0 = var_v0;
}
