#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003438A4(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_00349CB8(s32, M2C_UNK);                /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B35F0;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B35F0;
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_003438A4(temp_s0, 0, 0);
    func_00349CB8(temp_s0 + 0x3D0, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0033D0E0(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0033D14C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0033D1B8(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
