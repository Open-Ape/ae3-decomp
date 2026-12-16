#include "common.h"
#include "m2c_macros.h"

s32 DIntr(void);
s32 func_0043FBF0(void);
extern void **D_00744DB4;
extern u8 D_00698238[];

void func_0036E9E4(void) {
    void **var_t6;
    s32 temp_v0;
    s32 var_t5;
    void *temp_t6;

    temp_v0 = DIntr();
    for (var_t5 = 0; var_t5 < 0x40; var_t5++) {
        temp_t6 = D_00698238 + var_t5 * 0x30;
        if (M2C_FIELD(temp_t6, s32 *, 0) != 0) {
            for (var_t6 = M2C_FIELD(temp_t6, void ***, 4); var_t6 != NULL; var_t6 = *var_t6) {
            }
        }
    }
    for (var_t6 = *D_00744DB4; var_t6 != D_00744DB4; var_t6 = *var_t6) {
    }
    if (temp_v0 != 0) {
        func_0043FBF0();
    }
}
