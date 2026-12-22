#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0058DE6C();                      /* extern */
extern void *D_006971D8;
extern M2C_UNK D_006B2B68;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    *arg0 = &D_006B2B68;
    var_s0 = arg0;
    D_006971D8 = NULL;
    func_0058DE6C((u8 *)arg0 + 0xC0);
    func_00332734(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_00596F68(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00596FAC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
