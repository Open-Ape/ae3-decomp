#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00267004();                            /* extern */
M2C_UNK func_00279B84(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_00649DB0;

void func_0027A520(void) {
    M2C_UNK *temp_s0;

    temp_s0 = D_00649DB0;
    if (temp_s0 != NULL) {
        func_00279B84(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00649DB0 = NULL;
    func_00267004();
}
