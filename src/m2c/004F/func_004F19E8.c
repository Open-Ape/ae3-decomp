#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254FF0();                  /* extern */
M2C_UNK func_0025B5F0();                  /* extern */
M2C_UNK func_0025D548();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AE778;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE778;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x240);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x248);
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x244);
    if (temp_s0_2 != NULL) {
        func_0025D548(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    func_0025B5F0(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_004F1958(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_004F19E8(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
