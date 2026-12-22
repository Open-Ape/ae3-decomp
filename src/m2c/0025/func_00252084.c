#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024E410(M2C_UNK **);                  /* extern */
M2C_UNK func_0036EEA8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
s32 func_002520F8(void *arg0, s32 arg1);            /* static */

void func_00252084(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x10);
    if (temp_t7 != NULL) {
        func_0024E410(temp_t7);
        func_002520F8(arg0, 1);
        func_0036EEA8(*M2C_FIELD(arg0, M2C_UNK ***, 0x10));
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x10);
        if (temp_s0 != NULL) {
            func_0024E578(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, M2C_UNK ***, 0x10) = NULL;
    }
}
