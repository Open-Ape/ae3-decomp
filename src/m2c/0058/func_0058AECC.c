#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0058DE6C();                      /* extern */
extern void *D_00697154;
extern M2C_UNK *D_006B21A0;

static inline __attribute__((always_inline)) void destroy(M2C_UNK *arg0, int release) {
    M2C_UNK *var_s0;

    *arg0 = &D_006B21A0;
    var_s0 = arg0;
    D_00697154 = NULL;
    func_0058DE6C((u8 *)arg0 + 0x84);
    func_00332734(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0058AE88(M2C_UNK *arg0) {
    destroy(arg0, 0);
}

void func_0058AECC(M2C_UNK *arg0) {
    destroy(arg0, 1);
}
