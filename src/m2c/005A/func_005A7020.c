#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3428;
extern M2C_UNK D_006B3448;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3428;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &D_006B3448;
    func_003214CC((u8 *)arg0 + 0x48);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_005A6FCC(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_005A7020(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
