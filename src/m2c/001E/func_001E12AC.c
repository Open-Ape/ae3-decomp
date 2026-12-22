#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_004C6B74(void *);                      /* extern */
M2C_UNK func_004C6BA4(void *);                      /* extern */
M2C_UNK func_004C6BF8(s32, s32, M2C_UNK);           /* extern */
extern void *D_0063F8EC;

void func_001E12AC(void) {
    void *temp_s0;

    temp_s0 = D_0063F8EC;
    if (temp_s0 != NULL) {
        func_004C6BA4(temp_s0 + 0x18);
        func_004C6BA4(temp_s0 + 0xC);
        func_004C6BF8(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
        func_004C6B74(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
