#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B628();                            /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1A08;

void func_00320C3C(M2C_UNK **arg0) {
    *arg0 = &D_006B1A08;
    func_0020B628(arg0);
    func_0041A3B0(arg0);
}
