#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D4FC(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */

void func_0053F788(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    func_0038D4FC(*arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_0038D4FC(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
