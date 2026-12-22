#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_0033A1D0();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern void *D_00697168;
extern M2C_UNK D_006B26C0;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    *arg0 = &D_006B26C0;
    var_s0 = arg0;
    D_00697168 = NULL;
    func_0058DE6C((u8 *)arg0 + 0xB4);
    func_0033A1D0((u8 *)var_s0 + 0x80);
    func_00332734(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0059172C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00591778(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
