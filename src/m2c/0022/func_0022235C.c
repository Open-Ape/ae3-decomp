#include "common.h"
#include "m2c_macros.h"

s32 func_0029157C(void);
M2C_UNK func_0029161C(s32, M2C_UNK);
M2C_UNK func_002ABCA0(s32, f32, f32);
extern s32 D_006A3318;
extern void *D_006AE478;

void func_0022235C(s32 *arg0, s32 arg1, u8 arg2) {
    s32 temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != 0) {
        *arg0 = (arg1 >= temp_t7) ? arg1 : temp_t7;
    } else {
        *arg0 = arg1;
        func_002ABCA0(D_006A3318, 1.0f, 0.08f);
    }
    if (arg2) {
        func_0029161C(func_0029157C(), 0);
        if (D_006AE478 != NULL) {
            M2C_FIELD(D_006AE478, f32 *, 0x40) = 0.03f;
        }
    }
}
