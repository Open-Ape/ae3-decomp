#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00351358();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;

void func_005B1A04(M2C_UNK **arg0) {
    *arg0 = &D_006B1BC0;
    func_00351358(arg0);
    func_0041A3B0(arg0);
}
