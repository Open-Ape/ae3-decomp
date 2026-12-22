#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_00188234();                      /* extern */
M2C_UNK func_0018AA4C();                         /* extern */
M2C_UNK func_0018AC68();                         /* extern */
M2C_UNK func_001B1570();                      /* extern */
M2C_UNK func_0020B3B8();                         /* extern */
M2C_UNK func_00275C90();                         /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0041A3B0();                         /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006A85F8;
extern M2C_UNK D_006ABEB8;
extern M2C_UNK D_006AC998;
extern M2C_UNK D_006ACA30;
extern M2C_UNK D_006ACBF0;

void func_001AEA88(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AC998;
    var_s1 = M2C_FIELD(arg0, s32 *, 0x24);
    if (var_s1 == 0) {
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
    func_0018AC68(temp_t7_2);
block_6:
    M2C_FIELD(var_s0, M2C_UNK **, 0x1990) = &D_006ACA30;
    func_0020B3B8((s32) (var_s0 + 0x1994));
    M2C_FIELD(var_s0, M2C_UNK **, 0x1980) = &D_006A85F8;
    func_0020B3B8((s32) (var_s0 + 0x1984));
    func_001B1570(var_s0 + 0xBC0);
    func_00188234(var_s0 + 0x8C0);
    func_0017CD94(var_s0 + 0x838);
    func_0017CD94(var_s0 + 0x7E0);
    func_0020B3B8((s32) (var_s0 + 0x6BC));
    M2C_FIELD(var_s0, M2C_UNK **, 0x674) = &D_006ABEB8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x634) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006ACBF0;
    M2C_FIELD(var_s0, M2C_UNK **, 0x604) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5B8) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x560) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4B0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x470) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x3E0) = &D_006A65E8;
    func_0041A3B0((s32) var_s0);
    return;
}
