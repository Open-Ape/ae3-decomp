#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                   /* extern */
M2C_UNK func_0033A1D0();                      /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK *D_0069712C;
extern M2C_UNK *D_006B1D88;

static inline __attribute__((always_inline)) void destroy(M2C_UNK *arg0, int release) {
    M2C_UNK *var_s0;

    *arg0 = &D_006B1D88;
    var_s0 = arg0;
    D_0069712C = NULL;
    func_0033A1D0((u8 *)arg0 + 0xB4);
    func_0033A1D0((u8 *)var_s0 + 0x80);
    func_00332734(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0058338C(M2C_UNK *arg0) {
    destroy(arg0, 0);
}

void func_005833D8(M2C_UNK *arg0) {
    destroy(arg0, 1);
}
