#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                  /* extern */
M2C_UNK func_0037B4E8();                      /* extern */
M2C_UNK func_0037F83C();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_005E88A4();                    /* extern */
extern M2C_UNK D_006B65E8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 temp_t7;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B65E8;
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_0037F83C(var_s0);
    func_0041A3B0(var_s0);
block_2:
    func_0037B4E8((u8 *)var_s1 + 0x5C);
    temp_t7 = M2C_FIELD(var_s1, s32 *, 0x40);
    func_005E88A4(temp_t7, (s32) (M2C_FIELD(var_s1, s32 *, 0x48) - temp_t7) >> 2);
    func_00378190(var_s1);
    if (release)
        func_0041A3B0(var_s1);
    return;
}

void func_00604CF8(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00604D70(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
