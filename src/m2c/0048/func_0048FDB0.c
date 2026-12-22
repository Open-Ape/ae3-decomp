#include "common.h"
#include "m2c_macros.h"

s32 func_0010B1FC();                                /* extern */
s32 func_001815AC();                                /* extern */
void **func_0020B130();                       /* extern */
M2C_UNK func_0035AB88();              /* extern */
M2C_UNK (***func_0049D1F0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK **)))(M2C_UNK); /* static */
extern M2C_UNK (**D_0063D5B0)(M2C_UNK *);
extern M2C_UNK (*D_006A5CA0)(M2C_UNK **);
extern M2C_UNK (*D_006A5CD8)(M2C_UNK **);
extern M2C_UNK (*D_006A5D10)(M2C_UNK **);
extern M2C_UNK (*D_006A5D38)(M2C_UNK **);
extern M2C_UNK (*D_006A5D98)(M2C_UNK **);
extern M2C_UNK (*D_006A5EC8)(M2C_UNK **);
extern s128 D_006C3530;
extern s128 D_006C3540;

void func_0048FDB0(void *arg0) {
    s128 sp[2];
    void **temp_v0;
    void **temp_v0_2;
    void *var_s0;

    var_s0 = arg0;
    if ((func_0010B1FC() != 0) && (M2C_FIELD(var_s0, s32 *, 0x58) == 0)) {
        M2C_FIELD(var_s0, f32 *, 0x124) = (f32) (M2C_FIELD(var_s0, f32 *, 0x124) + M2C_FIELD(var_s0, f32 *, 0x120));
        if (func_001815AC() < M2C_FIELD(var_s0, s32 *, 0x12C)) {
            if (M2C_FIELD(var_s0, f32 *, 0x128) <= M2C_FIELD(var_s0, f32 *, 0x124)) {
                M2C_FIELD(var_s0, f32 *, 0x124) = 0.0f;
                func_0035AB88(sp, &D_006C3540);
                temp_v0 = func_0020B130(sp);
                if (temp_v0 != NULL) {
                    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006C3530);
                    if (temp_v0_2 != NULL) {
                        M2C_FIELD(*temp_v0_2, void (**)(void **, s32), 0x10)(temp_v0_2, 1);
                        goto block_7;
                    }
                }
            }
        } else {
block_7:
            M2C_FIELD(var_s0, f32 *, 0x124) = 0.0f;
        }
    }
}
