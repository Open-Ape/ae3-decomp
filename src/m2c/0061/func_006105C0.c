#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B6D70;

void func_006105C0(M2C_UNK **arg0) {
    *arg0 = &D_006B6D70;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
