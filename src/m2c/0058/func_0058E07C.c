#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016525C(void *, M2C_UNK);             /* extern */
M2C_UNK func_00325A74(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern void *D_00697154;
extern M2C_UNK D_006B2250;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &D_006B2250;
    func_0016525C(D_00697154 + 0xC8, 1);
    M2C_FIELD(D_00697154, s8 *, 0x100) = 0;
    func_00325A74(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0058E020(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0058E07C(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
