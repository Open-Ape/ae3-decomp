#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00324648(M2C_UNK **);                  /* extern */
void *func_00344D90(s32);                           /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1D20;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1D20;
    M2C_FIELD(M2C_FIELD(func_00344D90(M2C_FIELD(arg0, s32 *, 0x20)), void **, 8), s8 *, 0x2B0) = 0;
    func_00324648(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0058432C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00584370(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
