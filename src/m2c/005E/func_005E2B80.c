#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B54E0;

void func_005E2B80(M2C_UNK **arg0) {
    *arg0 = &D_006B54E0;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
