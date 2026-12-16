#include "common.h"
#include "m2c_macros.h"
void func_00288530();
void func_0054139C();
extern s32 D_0069999C;
extern M2C_UNK D_006999A8;

void func_003777C4(void) {
    M2C_UNK *var_s0;
    s32 temp_t7;

    temp_t7 = D_0069999C - 1;
    D_0069999C = temp_t7;
    if (temp_t7 == 0) {
        var_s0 = &D_006999A8;

        if (M2C_FIELD(var_s0, s32 *, 4) != 0) {
            func_0054139C(var_s0, M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), s32 *, 4));
            M2C_FIELD(var_s0, s32 *, 4) = 0;
            M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), void **, 8) = (void *) M2C_FIELD(&D_006999A8, void **, 0);
            M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), void **, 4) = 0;
            M2C_FIELD(M2C_FIELD(&D_006999A8, void **, 0), void **, 0xC) = (void *) M2C_FIELD(&D_006999A8, void **, 0);
        }
        func_00288530(0xD);
    }
}
