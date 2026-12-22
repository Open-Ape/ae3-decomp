#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00325A74(M2C_UNK **);                  /* extern */
M2C_UNK func_003555C4(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B2228;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2228;
    func_003555C4(M2C_FIELD(arg0, s32 *, 0x20) + 0x10);
    func_00325A74(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0058E6AC(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0058E6EC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
