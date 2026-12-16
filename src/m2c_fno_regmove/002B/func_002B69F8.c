/* matching device: -Os -G0 -fno-regmove preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_002B81CC();
extern s32 D_0064998C;
extern f32 D_00692670;
extern f32 D_00692680;

void func_002B69F8(void *arg0) {
    f32 *temp_t7;
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    s32 temp_t3;
    s32 temp_t6;
    s32 var_t4;
    void *temp_t5;

    temp_t3 = M2C_FIELD(arg0, s32 *, 0x178);
    var_f0 = -0.04f;
    if (temp_t3 != 0) {
        var_f0 = 0.0f;
    }
    var_t4 = 0;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x16C);
    do {
        temp_t6 = var_t4 * 4;
        temp_t5 = (void *)(temp_t6 + (s32)arg0);
        temp_t7 = (f32 *)(temp_t6 + (s32)&D_00692670);
        var_t4 += 1;
        M2C_FIELD(temp_t5, f32 *, 0x14C) = (f32) ((*temp_t7 + var_f0) * temp_f1);
        M2C_FIELD(temp_t5, f32 *, 0x15C) = (f32) (*(f32 *)(temp_t6 + (s32)&D_00692680) * temp_f1);
    } while (var_t4 < 4);
    if (temp_t3 != D_0064998C) {
        func_002B81CC(arg0, 0);
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x16C) * 1.56f;
    M2C_FIELD(arg0, f32 *, 0x16C) = temp_f0;
    if (temp_f0 >= 1.0f) {
        M2C_FIELD(arg0, f32 *, 0x16C) = 1.0f;
        M2C_FIELD(arg0, s32 *, 0x170) = 0;
        M2C_FIELD(arg0, f32 *, 0x1C4) = 0.23f;
        M2C_FIELD(arg0, s32 *, 0x148) = 2;
        /* matching device: order the adjacent field stores. */
        __asm__ volatile("" : : "m"(M2C_FIELD(arg0, s32 *, 0x148)) : "memory");
        M2C_FIELD(arg0, f32 *, 0x1C0) = 2.0f;
    }
}
