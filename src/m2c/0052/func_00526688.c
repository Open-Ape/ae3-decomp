#include "common.h"
#include "m2c_macros.h"

void func_0020B0E4(s32);
void *func_00221644(void);
M2C_UNK func_001656E8(M2C_UNK);                     /* extern */
M2C_UNK func_00202DE8(f32, f32);                    /* extern */
extern s128 D_006EFA80;

s32 func_00526688(void *arg0) {
    s32 var_v0;
    void **temp_v0;
    void **temp_v0_2;

    var_v0 = 1;
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        func_0020B0E4(-1);
        temp_v0 = func_00221644();
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006EFA80);
        M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 0, 0);
        func_001656E8(1);
        func_00202DE8(1.0f, 0.33f);
        var_v0 = 0;
    }
    return var_v0;
}
