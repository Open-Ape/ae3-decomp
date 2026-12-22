#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DE710(void *);                      /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */

void func_001DF07C(void **arg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0x142C);
    func_001DE710(temp_v0);
    *arg0 = temp_v0;
}
