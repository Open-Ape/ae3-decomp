#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_00188234();                      /* extern */
M2C_UNK func_0018AA4C();                         /* extern */
M2C_UNK func_0018AC68();                         /* extern */
M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_00275C90();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006ABAB0;
extern M2C_UNK D_006ABDC8;
extern M2C_UNK D_006ABEB8;

void func_0019DE54(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ABAB0;
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    if (var_s1 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s1);
    func_0041A3B0(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x70);
    if (temp_t7 == 0) {
        goto block_4;
    }
    func_0018AA4C(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0x74);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    func_0018AA4C(temp_t7_2);
block_6:
    temp_t7_3 = M2C_FIELD(var_s0, s32 *, 0x7C);
    if (temp_t7_3 == 0) {
        goto block_8;
    }
    func_0018AC68(temp_t7_3);
block_8:
    func_00188234(var_s0 + 0x8E0);
    func_0017CD94(var_s0 + 0x878);
    func_0017CD94(var_s0 + 0x820);
    func_0020B3B8(var_s0 + 0x6B0);
    M2C_FIELD(var_s0, M2C_UNK **, 0x668) = &D_006ABEB8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x634) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x614) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5E8) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5BC) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x58C) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x54C) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x500) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x470) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x3E0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006ABDC8;
    func_0041A3B0(var_s0);
    return;
}
