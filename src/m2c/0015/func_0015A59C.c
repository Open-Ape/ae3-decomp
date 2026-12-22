#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00404230();            /* extern */
M2C_UNK *(***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */
extern void **(***D_0063D564)(M2C_UNK);

void func_0015A59C(void ***arg0) {
    void **temp_t7;
    void **temp_t7_2;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, s32 (**)(void **), 4)(temp_t7);
        func_00404230(0, 0);
        temp_t7_2 = *arg0;
        if (temp_t7_2 != NULL) {
            M2C_FIELD(*temp_t7_2, void (**)(void **), 0x10)(temp_t7_2);
        }
        *arg0 = NULL;
    }
}
