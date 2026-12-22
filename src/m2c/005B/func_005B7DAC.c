#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626FB0();                            /* extern */

void func_005B7DAC(void *arg0, void *arg1) {
    func_00626FB0(arg0, arg1);
    M2C_FIELD(arg0, u8 *, 4) = (u8) M2C_FIELD(arg1, u8 *, 4);
}
