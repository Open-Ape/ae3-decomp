#include "common.h"
#include "m2c_macros.h"

void *func_00221644(void);
s32 func_00370660(f32);                             /* extern */
extern s128 D_006E8B40;

void func_004F263C(void *arg0) {
    void **temp_v0;
    void **temp_v0_2;

    M2C_FIELD(arg0, s32 *, 4) = 0xC;
    M2C_FIELD(arg0, s32 *, 8) = func_00370660(3.0f);
    temp_v0 = func_00221644();
    temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006E8B40);
    M2C_FIELD(*temp_v0_2, void (**)(void **, M2C_UNK, M2C_UNK), 8)(temp_v0_2, 1, 0);
}
