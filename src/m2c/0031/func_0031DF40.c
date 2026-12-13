#include "common.h"
#include "m2c_macros.h"

void *func_0020BA94();                              /* extern */
M2C_UNK func_0031D05C(void *);                      /* extern */
extern f32 D_00649800;

void func_0031DF40(void *arg0) {
    void *temp_v0;

    temp_v0 = func_0020BA94();
    if (temp_v0 == arg0) {
        if (M2C_FIELD(temp_v0, u8 *, 0x4D8) != 0) {
            func_0031D05C(temp_v0);
            return;
        }
        if (D_00649800 < 0.5f) {
            M2C_FIELD(temp_v0, u8 *, 0x4D8) = 1U;
        }
    }
}
