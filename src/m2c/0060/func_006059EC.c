#include "common.h"
#include "m2c_macros.h"

void **func_00221644();                             /* extern */
extern s128 D_0071BC20;

void func_006059EC(void *arg0) {
    void **temp_v0;
    void **temp_v0_2;

    if (M2C_FIELD(arg0, u8 *, 0x4F2) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x5F4) != 0) {
            temp_v0 = func_00221644();
            if (temp_v0 != NULL) {
                temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071BC20);
                if (temp_v0_2 != NULL) {
                    M2C_FIELD(*temp_v0_2, void (**)(void **), 0x10)(temp_v0_2);
                }
            }
        }
    }
}
