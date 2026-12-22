#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0057F3D0(M2C_UNK **);                  /* extern */
M2C_UNK func_0057F514(M2C_UNK **);                  /* extern */

void func_0031C27C(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_0057F3D0(temp_s0);
        func_0057F514(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
