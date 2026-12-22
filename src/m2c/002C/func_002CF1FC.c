#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001656DC(M2C_UNK);                     /* extern */
M2C_UNK func_0027F7FC(s32, M2C_UNK);                /* extern */
extern void *D_00693CA8;

void func_002CF1FC(void) {
    void *temp_s0;

    temp_s0 = D_00693CA8;
    if (M2C_FIELD(temp_s0, s16 *, 0x29E) != 2) {
        func_0027F7FC(M2C_FIELD(temp_s0, s32 *, 0x294), 0);
    }
    func_0027F7FC(M2C_FIELD(temp_s0, s32 *, 0x290), 1);
    func_001656DC(0);
    M2C_FIELD(temp_s0, s16 *, 0x29C) = -1;
}
