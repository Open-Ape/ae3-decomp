#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002639A4(M2C_UNK **);                  /* extern */
M2C_UNK func_00263B08(M2C_UNK **);                  /* extern */
M2C_UNK func_00265948(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_006496D8;

void func_00267004(void) {
    M2C_UNK **temp_s0;

    if (D_006496D8 != NULL) {
        func_00265948(M2C_FIELD(D_006496D8, s32 *, 0x64), 0, 0);
        func_00263B08(D_006496D8);
        temp_s0 = D_006496D8;
        if (temp_s0 != NULL) {
            func_002639A4(temp_s0);
            func_0041A3B0(temp_s0);
        }
        D_006496D8 = NULL;
    }
}
