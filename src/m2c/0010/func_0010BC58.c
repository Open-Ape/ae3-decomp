#include "common.h"
#include "m2c_macros.h"

M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);    /* extern */
void **func_00221644();                             /* extern */
extern s128 D_006B9850;

void func_0010BC58(void) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_00221644();
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006B9850);
    if (temp_v0_2 != NULL) {
        M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 1, 0);
        M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 0, 0);
    }
}
