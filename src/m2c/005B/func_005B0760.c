#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00381724();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B3970;

void func_005B0760(M2C_UNK **arg0) {
    *arg0 = &D_006B3970;
    func_00381724(arg0);
    func_0041A3B0(arg0);
}
