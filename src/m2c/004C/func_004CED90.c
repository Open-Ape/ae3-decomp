#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE420();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AD668;

void func_004CED90(M2C_UNK **arg0) {
    *arg0 = &D_006AD668;
    func_001EE420(arg0);
    func_0041A3B0(arg0);
}
