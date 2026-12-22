#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016D5F0();                            /* extern */
M2C_UNK (***func_0028A31C())(M2C_UNK **);           /* extern */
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
extern M2C_UNK D_006A5FD0;
extern M2C_UNK D_006A6000;
extern M2C_UNK (*D_006A6018)(M2C_UNK **);
extern M2C_UNK (*D_006A6030)(M2C_UNK **);

void func_0049F76C(void *arg0) {
    s32 *var_t6;
    s32 var_t7;
    void *var_s0;

    var_s0 = arg0;
    func_0016D5F0(arg0);
    M2C_FIELD(var_s0, void **, 0x120) = var_s0;
    M2C_FIELD(var_s0, s32 *, 0x264) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0x11C) = &D_006A6000;
    var_t6 = var_s0 + 0x124;
    M2C_FIELD(var_s0, s32 *, 0x268) = 0;
    M2C_FIELD(var_s0, s32 *, 0x270) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A5FD0;
    var_t7 = 0x4F;
loop_1:
    *var_t6 = 0;
    var_t7 -= 1;
    var_t6 += 1;
    if (var_t7 >= 0) {
        goto loop_1;
    }
    return;
}
