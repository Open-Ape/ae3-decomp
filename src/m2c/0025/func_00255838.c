#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00168534(M2C_UNK *);                   /* extern */
M2C_UNK func_00254FF0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00649444;
extern M2C_UNK D_006EB820;

void func_00255838(void) {
    M2C_UNK **temp_s0;

    func_00168534(&D_006EB820);
    temp_s0 = D_00649444;
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00649444 = NULL;
}
