#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern s128 D_0071C970;

void func_00383210(s32 arg0) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_00221644();
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071C970);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, s32), 8)(temp_v0_2, 1, arg0);
        }
    }
}
