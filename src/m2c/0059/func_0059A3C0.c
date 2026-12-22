#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325A74();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B2DC0;

void func_0059A3C0(M2C_UNK **arg0) {
    *arg0 = &D_006B2DC0;
    func_00325A74(arg0);
    func_0041A3B0(arg0);
}
