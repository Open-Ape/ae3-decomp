#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00324648();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1E20;

void func_00588774(M2C_UNK **arg0) {
    *arg0 = &D_006B1E20;
    func_00324648(arg0);
    func_0041A3B0(arg0);
}
