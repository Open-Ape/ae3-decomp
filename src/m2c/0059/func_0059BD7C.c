#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325A74();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B2F00;

void func_0059BD7C(M2C_UNK **arg0) {
    *arg0 = &D_006B2F00;
    func_00325A74(arg0);
    func_0041A3B0(arg0);
}
