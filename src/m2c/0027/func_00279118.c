#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_00519D90(void *);                      /* extern */
M2C_UNK func_00519DD4(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_00519DE4(s32);                         /* extern */
M2C_UNK func_00519E18(s32);                         /* extern */

void func_00279118(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_00519E18(temp_s0 + 0x18);
        func_00519DE4(temp_s0 + 0xC);
        func_00519DD4(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
        func_00519D90(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
