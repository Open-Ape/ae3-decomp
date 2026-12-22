#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_006496D8;

u8 func_00266FA4(void) {
    u8 var_v0;

    var_v0 = 0;
    if (D_006496D8 != NULL) {
        var_v0 = M2C_FIELD(D_006496D8, u8 *, 0x3C);
    }
    return var_v0;
}
