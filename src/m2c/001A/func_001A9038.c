#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018904C(void *, M2C_UNK);             /* extern */

s32 func_001A9038(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    func_0018904C(M2C_FIELD(arg0, void **, 4), 3);
    return 0;
}
