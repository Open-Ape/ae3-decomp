#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_0018AA4C();                         /* extern */
M2C_UNK func_0018AC68();                         /* extern */
M2C_UNK func_001A5A10();                      /* extern */
M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0020D160();                      /* extern */
M2C_UNK func_0023F9A0();                      /* extern */
M2C_UNK func_00275C90();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006AAB78;
extern M2C_UNK D_006AADD0;

void func_0018C5D0(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AAB78;
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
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
    func_0020D160(var_s0 + 0xD90);
    func_0023F9A0(var_s0 + 0xD40);
    func_0017CD94(var_s0 + 0xCE8);
    func_0017CD94(var_s0 + 0xC90);
    func_001A5A10(var_s0 + 0x8B0);
    func_0020B3B8(var_s0 + 0x774);
    M2C_FIELD(var_s0, M2C_UNK **, 0x708) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x6A0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x650) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x614) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5C8) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x520) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4E0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x450) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AADD0;
    func_0041A3B0(var_s0);
    return;
}
