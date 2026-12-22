#include "common.h"
#include "m2c_macros.h"

s32 *func_0016533C();                      /* extern */
M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0058DE6C();                      /* extern */
extern void *D_00697208;
extern M2C_UNK D_006B2F50;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B2F50;
    *func_0016533C((u8 *)arg0 + 0xF0) = 0;
    *func_0016533C((u8 *)var_s0 + 0xF4) = 0;
    D_00697208 = NULL;
    func_0058DE6C((u8 *)var_s0 + 0xC0);
    func_00332734(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_0059BEEC(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0059BF48(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
