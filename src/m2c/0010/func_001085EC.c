#include "common.h"
#include "m2c_macros.h"

void (***func_00108280())(void *, s32);     /* extern */

void func_001085EC(void) {
    void (***temp_v0)(void *, s32);

    temp_v0 = func_00108280();
    if (temp_v0 != NULL) {
        (**temp_v0)(temp_v0, 1);
        M2C_FIELD(*temp_v0, void (**)(void *), 0xC)(temp_v0);
    }
}
