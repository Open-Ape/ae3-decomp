#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE420();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B3EF8;

void func_005B6374(M2C_UNK **arg0) {
    *arg0 = &D_006B3EF8;
    func_001EE420(arg0);
    func_0041A3B0(arg0);
}
