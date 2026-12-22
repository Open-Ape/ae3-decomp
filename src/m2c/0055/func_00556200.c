#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E8380();                   /* extern */
M2C_UNK func_00252B8C();              /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0025A9DC();                      /* extern */
M2C_UNK func_0025B5F0();                  /* extern */
M2C_UNK func_0025C26C();                  /* extern */
M2C_UNK func_0025D548();                  /* extern */
M2C_UNK func_00305308();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK **D_0064968C;
extern M2C_UNK D_006B0A90;
extern M2C_UNK D_00702F00;
extern M2C_UNK D_00702FA8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0A90;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x280);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    func_001E8380(&D_00702F00);
    func_00252B8C(func_00252E1C(), &D_00702FA8);
    temp_s0 = D_0064968C;
    if (temp_s0 != NULL) {
        func_0025C26C(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x284);
    D_0064968C = NULL;
    if (temp_s0_2 != NULL) {
        func_0025D548(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    func_0025A9DC((u8 *)arg0 + 0x290);
    func_00305308((u8 *)arg0 + 0x240);
    func_0025B5F0(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0055612C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00556200(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
