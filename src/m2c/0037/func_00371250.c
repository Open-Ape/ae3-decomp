#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_005B9F94(void *);                      /* extern */

void func_00371250(void **arg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x28);
    func_005B9F94(temp_v0);
    *arg0 = temp_v0;
}
