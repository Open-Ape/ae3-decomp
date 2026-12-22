#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_00351358();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3778;
extern M2C_UNK D_006B3798;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3778;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x34) = &D_006B3798;
    func_003214CC(arg0 + 0x34);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_005AE730(void *arg0) {
    destroy(arg0, 0);
}

void func_005AE784(void *arg0) {
    destroy(arg0, 1);
}
