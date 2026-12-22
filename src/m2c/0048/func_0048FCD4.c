#include "common.h"
#include "m2c_macros.h"

s32 func_0010B1AC();                                /* extern */
void *func_001C3AF4();                   /* extern */
s32 func_001C3B5C();                                /* extern */
s128 *func_00246F88();                /* extern */
M2C_UNK (***func_0049D1F0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK **)))(M2C_UNK); /* static */
extern M2C_UNK (**D_0063D5B0)(M2C_UNK *);
extern M2C_UNK (*D_006A5CA0)(M2C_UNK **);
extern M2C_UNK (*D_006A5CD8)(M2C_UNK **);
extern M2C_UNK (*D_006A5D10)(M2C_UNK **);
extern M2C_UNK (*D_006A5D38)(M2C_UNK **);
extern M2C_UNK (*D_006A5D98)(M2C_UNK **);
extern M2C_UNK (*D_006A5EC8)(M2C_UNK **);
extern M2C_UNK D_006C3380;

void func_0048FCD4(s128 *arg0) {
    s128 *var_s0;
    s128 *var_s1;
    void *temp_v0;

    var_s1 = arg0;
    var_s0 = func_00246F88(&D_006C3380, func_001C3B5C());
    temp_v0 = func_001C3AF4(var_s0, func_0010B1AC());
    M2C_FIELD(var_s1, f32 *, 0x128) = M2C_FIELD(temp_v0, f32 *, 0x3C);
    M2C_FIELD(var_s1, s32 *, 0x12C) = M2C_FIELD(temp_v0, s32 *, 0x94);
}
