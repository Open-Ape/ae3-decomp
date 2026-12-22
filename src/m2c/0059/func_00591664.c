#include "common.h"
#include "m2c_macros.h"

void *func_0016533C();                        /* extern */
M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2548;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    void *temp_v0;

    var_s0 = arg0;
    *var_s0 = &D_006B2548;
    temp_v0 = func_0016533C((u8 *)arg0 + 0x50);
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    *var_s0 = &D_006B1BC0;
    func_00351358(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_00591614(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00591664(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
