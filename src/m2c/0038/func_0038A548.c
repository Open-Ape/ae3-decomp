#include "common.h"
#include "m2c_macros.h"

void func_0037AE94(void *, s128);                         /* extern */

void func_0038A548(void *arg0, s128 arg1) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0xE4);
    if (temp_t7 == NULL) {
        M2C_FIELD(arg0, s128 *, 0x70) = arg1;
        return;
    }
    func_0037AE94(temp_t7, arg1);
}
