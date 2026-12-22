#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025744C(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_002578F0(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_00257D1C();                      /* extern */
M2C_UNK func_002580AC();                      /* extern */
M2C_UNK func_0025B5F0(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0028E700(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0028EA44(M2C_UNK (***)(M2C_UNK));      /* extern */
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
    M2C_UNK (***var_s0)(M2C_UNK);
    M2C_UNK (***var_s2)(M2C_UNK);
    M2C_UNK (***var_s3)(M2C_UNK);
    void *var_s1;

    *arg0 = &D_006B09E8;
    var_s0 = arg0;
    var_s2 = (void *)((u8 *)arg0 + 0x8E0);
    var_s1 = (u8 *)var_s0 + 0x840;
    func_002578F0(var_s2);
    var_s3 = (void *)((u8 *)var_s0 + 0x238);
    func_002580AC(var_s1);
    func_0028EA44(var_s3);
    func_00288530(3);
    func_00288530(1);
    func_0025744C(var_s2);
    func_00257D1C(var_s1);
    func_0025744C((u8 *)var_s0 + 0x770);
    func_0028E700(var_s3);
    func_0025B5F0(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_002F84CC(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

void func_002F856C(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 0);
}

void func_002F860C(M2C_UNK (***arg0)(M2C_UNK)) {
    destroy(arg0, 1);
}
