#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017CD94();                      /* extern */
M2C_UNK func_0018AA4C();                         /* extern */
M2C_UNK func_0018AC68();                         /* extern */
M2C_UNK func_0018B238();                         /* extern */
M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0020D160();                      /* extern */
M2C_UNK func_00275C90();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006AAFA8;
extern M2C_UNK D_006AB218;

void func_00190C68(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AAFA8;
    var_s1 = M2C_FIELD(arg0, void **, 0x2C);
    if (var_s1 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s1);
    func_0041A3B0(var_s1);
block_2:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0xA0);
    if (temp_t7 == 0) {
        goto block_4;
    }
    func_0018AA4C(temp_t7);
block_4:
    temp_t7_2 = M2C_FIELD(var_s0, s32 *, 0xA4);
    if (temp_t7_2 == 0) {
        goto block_6;
    }
    func_0018AC68(temp_t7_2);
block_6:
    temp_t7_3 = M2C_FIELD(var_s0, s32 *, 0x390);
    if (temp_t7_3 == 0) {
        goto block_8;
    }
    func_0018B238(temp_t7_3);
block_8:
    func_0017CD94(var_s0 + 0x888);
    func_0017CD94(var_s0 + 0x830);
    func_0020B3B8(var_s0 + 0x6F4);
    M2C_FIELD(var_s0, M2C_UNK **, 0x688) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x620) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x5E4) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x598) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4F0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x4B0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x420) = &D_006A65E8;
    func_0020D160(var_s0 + 0x1C);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AB218;
    func_0041A3B0(var_s0);
    return;
}
