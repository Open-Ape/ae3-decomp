#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3F4();       /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */

void func_00314AE0(void **arg0, void *arg1) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_t6, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_0020B3F4(temp_t6 + 0x20, 0);
}
