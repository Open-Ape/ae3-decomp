#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001661EC();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5C80;

void func_0049CC58(M2C_UNK **arg0) {
    *arg0 = &D_006A5C80;
    func_001661EC(arg0);
    func_0041A3B0(arg0);
}
