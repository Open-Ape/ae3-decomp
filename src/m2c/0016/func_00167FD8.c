#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00167D4C(void *);                      /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */

void *func_00167FD8(void) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x60);
    func_00167D4C(temp_v0);
    return temp_v0;
}
