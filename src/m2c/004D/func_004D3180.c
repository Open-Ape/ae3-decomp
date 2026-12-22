#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
s32 func_002885D8(M2C_UNK, M2C_UNK *);              /* extern */
extern s32 D_006478C0;
extern s32 D_006478C4;
extern M2C_UNK D_006DE998;
extern M2C_UNK D_006DE9A8;

void func_004D3180(s32 arg0) {
    s32 var_t6;
    void *var_a0;

    var_t6 = 0xF;
    var_a0 = arg0 + 0x1D0;
    do {
        M2C_FIELD(var_a0, s32 *, 0x14) = 0;
        var_t6 -= 1;
        var_a0 += 0x30;
    } while (var_t6 != -1);
    func_00288498(0x14, 2, 0x40);
    D_006478C0 = func_002885D8(0x14, &D_006DE998);
    D_006478C4 = func_002885D8(0x14, &D_006DE9A8);
}
