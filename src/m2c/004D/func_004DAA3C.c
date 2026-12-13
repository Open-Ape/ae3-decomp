#include "common.h"
#include "m2c_macros.h"

unsigned char func_00207F84(void);
void *func_00221644(void);
void func_0026CCC0(void);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_002C32F8(u8);
void func_003A6AE4(s32);
s32 func_004DAE90(void *);                             /* extern */
extern void *D_006A3318;
extern void *D_006A331C;
extern s128 D_006DFE20;

s32 func_004DAA3C(void *arg0) {
    s32 var_v0;
    void **temp_v0;
    void **temp_v0_2;

    if (func_004DAE90(arg0 + 0xA0) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1A0) + 1);
        func_003A6AE4(0x3C);
        var_v0 = 1;
    } else {
        if (func_00207F84() == 0) {
            func_002ABCA0(D_006A3318, 1.0f, 0.083f);
            func_002B8354(D_006A331C, 1.0f, 0.083f);
        } else {
            func_002C32F8(1U);
        }
        func_0026CCC0();
        temp_v0 = func_00221644();
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006DFE20);
        M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 0, 0);
        M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK), 0xC)(temp_v0_2, 1);
        var_v0 = 0;
    }
    return var_v0;
}
