#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_002C5E18(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00693D24;

void func_002D9A44(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00693D24;
    if (temp_s0 != NULL) {
        func_002C5E18(M2C_FIELD(temp_s0, s32 *, 8));
        func_00288530(0x21);
        func_00288530(0x1B);
        func_0041A3B0(temp_s0);
    }
    D_00693D24 = NULL;
}
