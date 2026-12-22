#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B0E4();                         /* extern */
void **func_00221644();                             /* extern */
extern s128 D_0071D9E0;
extern s128 D_0071DAB0;

s32 func_00618104(void *arg0) {
    s32 (***temp_v0)(M2C_UNK);
    s32 var_s0;
    s32 var_v0;
    void **temp_a0;
    void **temp_v0_2;
    void **temp_v0_3;

    temp_a0 = M2C_FIELD(arg0, void ***, 4);
    var_s0 = 1;
    temp_v0 = M2C_FIELD(*temp_a0, s32 (***(**)(void **, s128))(M2C_UNK), 8)(temp_a0, D_0071D9E0);
    if (temp_v0 != NULL) {
        var_s0 = (**temp_v0)(temp_v0) == 0;
    }
    var_v0 = 1;
    if (var_s0 == 0) {
        func_0020B0E4(-1);
        temp_v0_2 = func_00221644();
        temp_v0_3 = M2C_FIELD(*temp_v0_2, void **(**)(void **, s128), 8)(temp_v0_2, D_0071DAB0);
        M2C_FIELD(*temp_v0_3, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_3, 0, 0);
        var_v0 = 0;
    }
    return var_v0;
}
