#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00181B28(void *);                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_002782E0(void *);                      /* extern */

s32 func_001958D0(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x490);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x490);
    func_00181B28(arg0 + 0x860);
    func_002782E0(M2C_FIELD(arg0, void **, 0x14));
    return 0;
}
