#include "common.h"
#include "m2c_macros.h"

void **func_0032D214();                             /* extern */
extern f32 D_00635488;
extern s128 D_0071A500;

void func_005F0FB4(void *arg0) {
    void **temp_v0;
    void *temp_v0_2;

    temp_v0 = func_0032D214();
    if ((temp_v0 != NULL) && (temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_0071A500), (temp_v0_2 != NULL))) {
        if (M2C_FIELD(temp_v0_2, f32 *, 4) > 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x524) = (f32) (M2C_FIELD(arg0, f32 *, 0x524) + (D_00635488 * 15.0f));
        } else {
            M2C_FIELD(arg0, f32 *, 0x524) = 0.0f;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x524) = 0.0f;
    }
}
