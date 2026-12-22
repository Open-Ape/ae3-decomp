#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(s32);                                  /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DA94(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB00(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DBD8(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DC44(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
M2C_UNK (***func_0051BEFC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BF70(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BFE0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C050(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C0B8(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C144(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C4FC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
M2C_UNK (***func_0051C684(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
extern M2C_UNK (*D_006A4438)(M2C_UNK **);
extern M2C_UNK (*D_006A4470)(M2C_UNK **);
extern M2C_UNK (*D_006A4508)(M2C_UNK **);
extern M2C_UNK (*D_006A4B48)(M2C_UNK **);
extern M2C_UNK (*D_006AF7B8)(M2C_UNK **);
extern M2C_UNK (*D_006AF7F0)(M2C_UNK **);

void **func_0051DA48(void **arg0, s32 arg1, void **arg2) {
    void **temp_t7_2;
    void **var_s1;
    void *temp_t7;
    void *var_s0;

    temp_t7 = *arg2;
    var_s1 = arg0;
    var_s0 = M2C_FIELD(temp_t7, void **, 0);
    temp_t7_2 = M2C_FIELD(temp_t7, void ***, 4);
    *temp_t7_2 = var_s0;
    M2C_FIELD(var_s0, void ***, 4) = temp_t7_2;
    free((s32) temp_t7);
    *var_s1 = var_s0;
    return var_s1;
}
