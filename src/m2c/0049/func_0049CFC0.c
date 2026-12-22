#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0028A31C())(M2C_UNK **);           /* extern */
s32 *func_0044E280();                            /* extern */
s32 *func_00101584(s32);                                   /* extern */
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

void func_0049CFC0(s32 arg0, s32 *arg1) {
    s32 *var_s0;
    s32 *var_v0;

    var_s0 = arg1;
    var_v0 = func_00101584(0xC);
    if (var_v0 != NULL) {
        goto block_2;
    }
    var_v0 = func_0044E280(0xC);
block_2:
    {
        s32 *q = var_v0 + 2;
        if (q == NULL) {
            goto block_4;
        }
        *q = *var_s0;
    }
block_4:
    return;
}
