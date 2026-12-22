#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038A798();                            /* extern */

void func_0038A828(void *arg0, s128 arg1) {
    M2C_FIELD(arg0, s128 *, 0x80) = arg1;
    func_0038A798(arg0);
    func_0038A658(arg0);
}
