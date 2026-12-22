#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002464D0();                      /* extern */
M2C_UNK func_0031BC24();                         /* extern */
M2C_UNK func_00339E74();                      /* extern */

void func_0033AAEC(void *arg0) {
    s32 temp_t7;
    void **temp_t7_2;

    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_t7 != 0) {
            func_0031BC24(temp_t7);
        }
        temp_t7_2 = M2C_FIELD(arg0, void ***, 0x30);
        if (temp_t7_2 != NULL) {
            M2C_FIELD(*temp_t7_2, void (**)(void **), 4)(temp_t7_2);
        }
        func_00339E74(arg0 + 0x10);
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x20) != 0) {
            M2C_FIELD(arg0, s8 *, 0x10) = 1;
        }
        func_002464D0(M2C_FIELD(arg0, void **, 8));
    }
}
