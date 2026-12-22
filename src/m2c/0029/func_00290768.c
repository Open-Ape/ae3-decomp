#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00244728(M2C_UNK **, M2C_UNK);         /* extern */
extern u8 D_006354E0;
extern u8 D_006354EC;
extern M2C_UNK **D_00691FD4;

void func_00290768(void) {
    s32 var_t6;

    var_t6 = 0;
    if (D_006354EC != 0) {
        var_t6 = D_006354E0 == 0;
    }
    if (var_t6 & 0xFF) {
        func_00244728(D_00691FD4, 0);
    }
}
