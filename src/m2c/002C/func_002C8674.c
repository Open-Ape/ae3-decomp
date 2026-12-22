#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern s128 D_006FB080;

void func_002C8674(void) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_00221644();
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006FB080);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 1, 0);
        }
    }
}
