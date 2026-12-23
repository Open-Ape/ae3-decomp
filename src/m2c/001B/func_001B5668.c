#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 q[2]; } M2CBlk2;
s32 func_00180CD4();
s32 func_00207F84();
void **entities_find_0020B130();
extern f32 D_00635488;
extern M2CBlk2 D_006D5A10;
extern s128 D_006D5A30;

s32 func_001B5668(void *arg0, void *arg1) {
    f32 temp_f0;
    void **temp_v0;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, f32 *, 0x6D0) != 0.0f) {
        if ((func_00207F84() == 0) && (M2C_FIELD(arg0, s32 *, 0x6CC) == 1)) {
            temp_v0 = entities_find_0020B130(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_006D5A10); bv_t; }));
            temp_v0_2 = M2C_FIELD(*temp_v0, void *(**)(void **, s128), 8)(temp_v0, D_006D5A30);
            if ((temp_v0_2 != NULL) && (M2C_FIELD(temp_v0_2, u8 *, 4) != 0)) {
                func_00180CD4(arg1, 3);
            }
        } else {
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x6D0) - D_00635488;
            M2C_FIELD(arg0, f32 *, 0x6D0) = temp_f0;
            if (temp_f0 <= 0.0f) {
                func_00180CD4(arg1, 3);
                M2C_FIELD(arg0, f32 *, 0x6D0) = 0.0f;
            }
        }
    }
    return 0;
}
