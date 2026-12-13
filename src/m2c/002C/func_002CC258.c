#include "common.h"
#include "m2c_macros.h"

s32 func_002C216C();                                /* extern */
s32 func_002CF258();                                /* extern */
M2C_UNK func_002D9B1C();                            /* extern */
M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038F028(s32, s32, f32);               /* extern */

void func_002CC258(void *arg0) {
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40);
    if (temp_t7 >= 0) {
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x44);
        switch (temp_t6) {                          /* irregular */
        case 0:
            func_0038F028(M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x20), (f32) temp_t7);
            func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x34), 8);
            func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x38), 8);
            func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x3C), 8);
            temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x40) + 1;
            M2C_FIELD(arg0, s32 *, 0x40) = temp_t7_2;
            if (temp_t7_2 >= 0xB) {
                M2C_FIELD(arg0, s32 *, 0x40) = 0xA;
                M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + 1);
                func_002D9B1C();
                return;
            }
            break;
        case 1:
            if ((func_002CF258() != 0) && (func_002C216C() != 0)) {
                func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x34), 8);
                func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x38), 8);
                func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x3C), 8);
                return;
            }
            break;
        }
    }
}
