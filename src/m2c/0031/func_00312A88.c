#include "common.h"
#include "m2c_macros.h"

void **func_0020B130();                          /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern s128 D_00707740;

void func_00312A88(void *arg0) {
    void (***temp_v0_2)(void *, s32);
    void **temp_v0;

    temp_v0 = func_0020B130(arg0);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, void (***(**)(void **, s128))(void *, s32), 8)(temp_v0, D_00707740);
        if (temp_v0_2 != NULL) {
            (**temp_v0_2)(temp_v0_2, 1);
        }
    }
}
