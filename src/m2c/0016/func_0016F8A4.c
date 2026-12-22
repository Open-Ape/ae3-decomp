#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_0018AA4C();                         /* extern */
M2C_UNK func_0018AC68();                         /* extern */
M2C_UNK func_0020B3B8();                  /* extern */
M2C_UNK func_0020D160();                      /* extern */
M2C_UNK func_00275C90();                  /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A6290;
extern M2C_UNK D_006A64F0;
extern M2C_UNK D_006A65E8;

void func_0016F8A4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 temp_t7;
    s32 temp_t7_2;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A6290;
    var_s1 = M2C_FIELD(arg0, M2C_UNK ***, 0x34);
    if (var_s1 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s1);
    func_0041A3B0(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x90);
    if (temp_t7 == 0) {
        goto block_4;
    }
    func_0018AA4C(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0x94);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    func_0018AC68(temp_t7_2);
block_6:
    func_0017CD94((u8 *)var_s0 + 0x958);
    func_0017CD94((u8 *)var_s0 + 0x900);
    func_0020B3B8((u8 *)var_s0 + 0x7EC);
    func_0020B3B8((u8 *)var_s0 + 0x7E4);
    M2C_FIELD(var_s0, M2C_UNK **, 0x778) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x710) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x6C0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x684) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x638) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x590) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x550) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4C0) = &D_006A65E8;
    func_0020D160((u8 *)var_s0 + 0x10);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A64F0;
    func_0041A3B0(var_s0);
    return;
}
