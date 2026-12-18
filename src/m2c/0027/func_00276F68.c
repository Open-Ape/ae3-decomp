#include "common.h"
#include "m2c_macros.h"

void func_0023DEC0(s32, s32);
void func_002775FC(void *, s32);
s32 func_002785B8(void *);
extern f32 D_00635488;

void func_00276F68(void *arg0, s32 arg1, u32 arg2, u8 arg3)
{
    f32 temp_f1;
    s32 temp_a3;
    s32 temp_v0;
    s32 var_t7;
    void **temp_a0;
    void *temp_s0;
    void *temp_s3;
    void *temp_t6;

    temp_a3 = arg3 & 0xFF;
    if (arg2 < 2U) {
        temp_s0 = (void *)((arg2 * 0x4C) + (u32)arg0);
        M2C_FIELD(temp_s0, s32 *, 0xEC) = arg1;
        if (temp_a3 != 0) {
            temp_s3 = temp_s0 + 0xD8;
            func_0023DEC0(arg1, M2C_FIELD(temp_s0, s32 *, 0xE8));

            M2C_FIELD(temp_s0, s32 *, 0xEC) = 0;
            if (M2C_FIELD(temp_s0, u8 *, 0x11C) != 0) {
                var_t7 = M2C_FIELD(temp_s0, s32 *, 0xE0) != 0;
            } else {
                var_t7 = M2C_FIELD(temp_s0, s32 *, 0xD8) != 0;
            }
            if ((u8)var_t7) {
                temp_t6 = M2C_FIELD(temp_s3, void **, 0x10);
                if (M2C_FIELD(temp_t6, s32 *, 0) & 0x10) {
                    temp_f1 = M2C_FIELD(temp_t6, f32 *, 0x14) - D_00635488;
                    M2C_FIELD(temp_t6, f32 *, 0x14) = temp_f1;
                    if (temp_f1 <= 0.0f) {
                        temp_v0 = func_002785B8(temp_s3);
                        temp_a0 = M2C_FIELD(arg0, void ***, 0x10);
                        if ((temp_a0 != NULL) && (temp_v0 != 0)) {
                            M2C_FIELD(*temp_a0, void (**)(void **, void *), 8)(temp_a0, arg0);
                        }
                    }
                }
            }
            func_002775FC(arg0, arg2);
        }
    }
}
