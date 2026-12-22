#include "common.h"
#include "m2c_macros.h"

s8 *func_0041B800(M2C_UNK);                         /* extern */
M2C_UNK func_005B2FD4(s8 *);                        /* extern */

void func_0035466C(s8 **arg0) {
    s8 *temp_v0;

    temp_v0 = func_0041B800(0xE0);
    func_005B2FD4(temp_v0);
    *arg0 = temp_v0;
}
