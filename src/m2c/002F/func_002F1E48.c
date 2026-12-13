#include "common.h"
#include "m2c_macros.h"

s32 func_0025B1E0(void *);
void func_0025B2AC(void *);
void func_002ED4DC(void *, s32, s32);
M2C_UNK func_0025B320(void *);                      /* extern */
f32 func_002EB8F0(void *);                          /* extern */
extern f32 D_00635488;
extern void *D_00695040[];

void func_002F1E48(void *arg0, void *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_v0;
    void *temp_s0;
    void *temp_t5;

    if (M2C_FIELD(arg0, u8 *, 0x2D31) == 0) {
        func_002ED4DC(arg0, 1, -1);
        return;
    }
    temp_v0 = func_0025B1E0(arg1);
    if (temp_v0 != 0) {
        if (temp_v0 != 1) {
            goto block_5;
        }
        goto block_14;
    }
    func_0025B2AC(arg1);
block_14:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2D48) - D_00635488;
    M2C_FIELD(arg0, f32 *, 0x2D48) = temp_f1;
    if (temp_f1 < 0.0f) {
        M2C_FIELD(arg0, s32 *, 0x2D40) = 0;
        func_0025B320(arg1);
        return;
    }
    func_002ED4DC(arg0, 1, -1);
block_5:
    temp_t5 = M2C_FIELD(arg0, void **, 0x290);
    if (temp_t5 != NULL) {
        if (M2C_FIELD(temp_t5, s32 *, 0x2A0) == 6) {
            temp_s0 = D_00695040[M2C_FIELD(temp_t5, s32 *, 0x2A4)];
            if (func_002EB8F0(arg0) < M2C_FIELD(temp_s0, f32 *, 4)) {
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2D50) - D_00635488;
                M2C_FIELD(arg0, f32 *, 0x2D50) = temp_f1_2;
                if (temp_f1_2 < 0.0f) {
                    M2C_FIELD(arg0, s32 *, 0x2D40) = 4;
                    func_0025B320(arg1);
                }
            }
        }
    }
}
