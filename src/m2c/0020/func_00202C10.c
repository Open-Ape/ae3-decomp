#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern s128 D_006DE070;

s32 func_00202C10(void) {
    void **temp_v0;
    void **temp_v0_2;

    temp_v0 = func_00221644();
    if (temp_v0 == NULL) return 0;
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006DE070);
    if (temp_v0_2 == NULL) return 0;
    return M2C_FIELD(*temp_v0_2, s32 (**)(void **), 4)(temp_v0_2);
}
