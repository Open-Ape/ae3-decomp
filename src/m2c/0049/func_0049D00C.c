#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0028A31C())(M2C_UNK **);           /* extern */
M2C_UNK func_0049CFA0();             /* extern */
M2C_UNK (***func_0049D1F0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK **)))(M2C_UNK); /* static */
extern M2C_UNK (**D_0063D5B0)(M2C_UNK *);
extern M2C_UNK (*D_0063D690)(M2C_UNK **);
extern M2C_UNK (*D_006A5CA0)(M2C_UNK **);
extern M2C_UNK (*D_006A5CD8)(M2C_UNK **);
extern M2C_UNK (*D_006A5D10)(M2C_UNK **);
extern M2C_UNK (*D_006A5D38)(M2C_UNK **);
extern M2C_UNK (*D_006A5D98)(M2C_UNK **);
extern M2C_UNK (*D_006A5E90)(M2C_UNK **);
extern M2C_UNK (*D_006A5EC8)(M2C_UNK **);
extern M2C_UNK (*D_006A6018)(M2C_UNK **);
extern M2C_UNK (*D_006A6030)(M2C_UNK **);

void **func_0049D00C(void **arg0, s32 arg1, void **arg2) {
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
    func_0049CFA0(temp_t7, 1);
    *var_s1 = var_s0;
    return var_s1;
}
