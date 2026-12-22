#include "common.h"
#include "m2c_macros.h"

s32 func_00402E38(s32);                             /* extern */
M2C_UNK func_00402F18(s32, s32);                    /* extern */
M2C_UNK func_005B5674(void *);                      /* extern */

void func_005B51C0(void *arg0) {
    s32 temp_t7_2;
    s32 temp_v0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x50);
    if (temp_t7 != NULL) {
        func_005B5674(temp_t7);
        if (M2C_FIELD(arg0, s32 *, 0x54) == 0) {
            temp_t7_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), s32 *, 0x14);
            if (temp_t7_2 != 0) {
                temp_v0 = func_00402E38(temp_t7_2);
                M2C_FIELD(arg0, s32 *, 4) = temp_v0;
                func_00402F18(temp_v0, M2C_FIELD(arg0, s32 *, 0x14));
                M2C_FIELD(arg0, s32 *, 0x54) = 1;
            }
        }
    }
}
