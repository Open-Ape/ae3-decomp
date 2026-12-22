#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0034C8D8(s32, M2C_UNK);                /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B1BE0;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BE0;
    func_0034C8D8(M2C_FIELD(arg0, s32 *, 0x2C), 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00582D74(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00582DC0(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
