#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325A74(M2C_UNK **);                  /* extern */
M2C_UNK func_003466E4(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B2FE0;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2FE0;
    func_003466E4(M2C_FIELD(arg0, s32 *, 0x20), 0, 0);
    func_00325A74(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0059C574(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0059C5B8(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
