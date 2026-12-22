#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B62F0;

void func_005FBBCC(M2C_UNK **arg0) {
    *arg0 = &D_006B62F0;
    func_00378190(arg0);
    func_0041A3B0(arg0);
}
