#include "common.h"
#include "m2c_macros.h"

void **func_0041B800(M2C_UNK);                      /* extern */
M2C_UNK func_00519BA8(void **);                     /* extern */

void func_0027902C(void ***arg0) {
    void **temp_v0;

    temp_v0 = func_0041B800(0x2C);
    func_00519BA8(temp_v0);
    *arg0 = temp_v0;
}
