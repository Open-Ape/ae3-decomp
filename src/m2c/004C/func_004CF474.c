#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_004CF5F0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_004CF6C8(M2C_UNK *);                   /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */

void func_004CF474(void *arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_t7;
    M2C_UNK *var_s0;
    s32 temp_t5;
    s32 temp_t5_2;
    void *temp_t6;
    void *temp_t6_2;
    void *var_s1;
    void *var_s2;
    void *var_s3;

    var_s1 = arg0;
    var_s2 = arg0 + 8;
    var_s3 = arg0 + 4;
    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0);
    if (temp_t7 != NULL) {
        func_004CF6C8(temp_t7);
        var_s0 = M2C_FIELD(var_s1, M2C_UNK **, 0);
        if (var_s0 != NULL) {
            func_004CF6C8(var_s0);
            func_004CF5F0(*var_s0, 1);
            func_0041A3B0(var_s0);
        }
    }
    temp_t6 = M2C_FIELD(var_s1, void **, 8);
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0(temp_t6 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(var_s2);
    temp_t6_2 = M2C_FIELD(var_s1, void **, 4);
    temp_t5_2 = M2C_FIELD(temp_t6_2, s32 *, -4);
    M2C_FIELD(temp_t6_2, s32 *, -4) = (s32) (temp_t5_2 - 1);
    if (temp_t5_2 <= 0) {
        func_00627FC0(temp_t6_2 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(var_s3);
}
