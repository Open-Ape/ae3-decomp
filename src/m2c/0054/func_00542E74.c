#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B628(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern void *D_00692720;
extern M2C_UNK D_006B0390;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **var_a0;
    M2C_UNK **var_a0_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0390;
    var_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x140);
loop_1:
    if (var_a0 != NULL) {
        temp_s0 = M2C_FIELD(var_a0, M2C_UNK ***, 0x74);
        func_0041A3B0(var_a0);
        var_a0 = temp_s0;
        goto loop_1;
    }
    var_a0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x144);
loop_5:
    if (var_a0_2 != NULL) {
        temp_s0_2 = M2C_FIELD(var_a0_2, M2C_UNK ***, 0xB8);
        func_0041A3B0(var_a0_2);
        var_a0_2 = temp_s0_2;
        goto loop_5;
    }
    D_00692720 = NULL;
    func_0020B628(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_00542E00(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00542E74(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
