#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00691FCC;

void func_0028FCA4(void) {
    M2C_UNK **temp_s0;

    func_0028F308();
    temp_s0 = D_00691FCC;
    if (temp_s0 != NULL) {
        func_0028F640(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00691FCC = NULL;
}
