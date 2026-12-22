#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE308(M2C_UNK **);                  /* extern */
M2C_UNK func_001EE53C(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK D_00698214;
extern M2C_UNK D_006B3F90;

void func_0036BA28(void) {
    M2C_UNK **temp_v0;

    if (M2C_FIELD(&D_00698214, u8 *, 1) == 0) {
        temp_v0 = func_0041B800(0x30);
        func_001EE308(temp_v0);
        *temp_v0 = &D_006B3F90;
        func_001EE53C(temp_v0);
        M2C_FIELD(&D_00698214, u8 *, 1) = 1U;
    }
}
