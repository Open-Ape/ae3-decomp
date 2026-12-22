#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00229338(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */

void func_00229788(M2C_UNK ***arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x20);
    func_00229338(temp_v0);
    *arg0 = temp_v0;
}
