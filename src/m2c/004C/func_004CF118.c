#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AD7F0;

void func_004CF118(M2C_UNK **arg0) {
    *arg0 = &D_006AD7F0;
    func_001EF33C(arg0);
    func_0041A3B0(arg0);
}
