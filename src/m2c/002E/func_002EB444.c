#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00271964(M2C_UNK **);                  /* extern */
M2C_UNK func_00271990(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_0072D4D0;
extern s8 D_0072D4D8;

void func_002EB444(void) {
    M2C_UNK **temp_s0;

    if (D_0072D4D8 == 0) {
        D_0072D4D8 = 1;
        D_0072D4D0 = NULL;
    }
    if (D_0072D4D0 != NULL) {
        func_00271990(D_0072D4D0, 0);
        temp_s0 = D_0072D4D0;
        if (temp_s0 != NULL) {
            func_00271964(temp_s0);
            func_0041A3B0(temp_s0);
        }
        D_0072D4D0 = NULL;
    }
}
