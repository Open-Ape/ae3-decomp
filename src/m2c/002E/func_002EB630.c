#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_0025B5F0(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0041A3B0(M2C_UNK (***)(M2C_UNK));      /* extern */
extern M2C_UNK (*D_006B0970)(M2C_UNK **);
extern M2C_UNK (*D_006B09A0)(M2C_UNK **);
extern M2C_UNK (*D_006B09C8)(M2C_UNK **);
extern M2C_UNK (*D_006B09D8)(M2C_UNK **);
extern M2C_UNK (*D_006B09E8)(M2C_UNK **);
extern M2C_UNK (*D_006B0AA0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AB0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AC0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AD0)(M2C_UNK **);
extern M2C_UNK (*D_006B0B00)(M2C_UNK **);
extern M2C_UNK (*D_006B0B10)(M2C_UNK **);

static inline __attribute__((always_inline)) void destroy(M2C_UNK (***arg0)(M2C_UNK), int release) {
    M2C_UNK (***var_s1)(M2C_UNK);
    void *var_s0;

    *arg0 = &D_006B0970;
    var_s0 = (u8 *)arg0 + 0x298;
    var_s1 = arg0;
    if (func_001651E4(var_s0) == 0) {
        goto block_2;
    }
    func_00165220(var_s0);
block_2:
    func_0025B5F0(var_s1);
    if (release)
        func_0041A3B0(var_s1);
    return;
}

void func_002EB580(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

void func_002EB5D8(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

void func_002EB630(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 1);
}
