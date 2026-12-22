#include "common.h"
#include "m2c_macros.h"

void func_0025B7C4(void *arg0, s128 *arg1) {
    M2C_FIELD(arg0, void **, 0x230) = (u8 *)arg0 + 4;
    M2C_FIELD(arg0, s128 *, 0x220) = *arg1;
    M2C_FIELD(arg0, s32 *, 0x214) = 0;
    func_0025B66C(arg0);
}
