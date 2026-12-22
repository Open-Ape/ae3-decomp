#include "common.h"
#include "m2c_macros.h"

void *func_0020BA94();                              /* extern */

void *func_001089CC(void *arg0) {
    void *temp_v0;

    temp_v0 = func_0020BA94();
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    return arg0;
}
