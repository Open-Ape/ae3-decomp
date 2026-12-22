#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_0018AA4C();                         /* extern */
M2C_UNK func_0018AC68();                         /* extern */
M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_00275C90();                  /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006AD040;
extern M2C_UNK D_006AD300;

void func_001B8588(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 temp_t7;
    s32 temp_t7_2;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD040;
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x10);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s0);
    func_0041A3B0(var_s0);
block_2:
    temp_t7 = M2C_FIELD(var_s1, s32 *, 0x14);
    if (temp_t7 == 0) {
        goto block_4;
    }
    func_0018AA4C(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s1, s32 *, 0x18);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    func_0018AC68(temp_t7_2);
block_6:
    func_0017CD94((u8 *)var_s1 + 0x4D0);
    func_0020B3B8((u8 *)var_s1 + 0x3D8);
    M2C_FIELD(var_s1, M2C_UNK **, 0x3A4) = &D_006A65E8;
    M2C_FIELD(var_s1, M2C_UNK **, 0x380) = &D_006A65E8;
    M2C_FIELD(var_s1, M2C_UNK **, 0x34C) = &D_006A65E8;
    M2C_FIELD(var_s1, M2C_UNK **, 0x2B0) = &D_006A65E8;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006AD300;
    func_0041A3B0(var_s1);
    return;
}
