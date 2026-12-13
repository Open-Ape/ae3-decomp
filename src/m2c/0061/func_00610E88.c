#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern s128 D_0071C8D0;

void func_00610E88(void) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_00221644();
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071C8D0);
        if (temp_v0_2 != NULL) {
            M2C_FIELD(*temp_v0_2, void (**)(void **), 0x10)(temp_v0_2);
        }
    }
}
