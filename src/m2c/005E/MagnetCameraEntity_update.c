#include "common.h"
#include "m2c_macros.h"
int playerCamera_find();
void *Matrix_invert();
void EntityStateMachine_update();
void *EntityTransform_makeMatrix();
void Timer_advance(void *, f32);
void Matrix_construct();
s128 simd_withW(s128, f32);
u128 multiplyMatrixVector();
u128 Vector_withHeight(u128, f32);

void MagnetCameraEntity_update(void *arg0) {
    u8 sp[0xC0] __attribute__((aligned(16)));
    f32 var_f20;
    f32 var_f21;
    /* matching device: pin var_s0 to its original register. */
    register s128 *var_s0 asm("s0");
    s128 *var_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *var_s1;
    void *var_s3;
    void *var_s4;

    var_s3 = arg0;
    if (M2C_FIELD(var_s3, u8 *, 0x1D0) != 0) {
        Timer_advance(arg0 + 0x1D4, 1.0f);
    } else {
        M2C_FIELD(var_s3, s32 *, 0x1D4) = 0;
    }
    temp_v0 = (void *)playerCamera_find();
    var_s4 = temp_v0;
    if (temp_v0 != NULL) {
        var_s2 = M2C_FIELD(var_s3, s128 **, 0x1D8);
        var_f21 = 0.0f;
        var_f20 = 1.0f;
        var_s0 = (s128 *)(sp + 0x80);
        var_s1 = (void *)playerCamera_find();
        temp_v0_2 = EntityTransform_makeMatrix(var_s3 + 0xF0);
        M2C_FIELD(sp, s128 *, 0x0) = M2C_FIELD(temp_v0_2, s128 *, 0x0);
        M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(temp_v0_2, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(temp_v0_2, s128 *, 0x20);
        M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(temp_v0_2, s128 *, 0x30);
        Matrix_construct(var_s0);
        temp_v0_3 = Matrix_invert(var_s0, sp);
        M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(temp_v0_3, s128 *, 0);
        M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(temp_v0_3, s128 *, 0x10);
        M2C_FIELD(sp, s128 *, 0x60) = M2C_FIELD(temp_v0_3, s128 *, 0x20);
        M2C_FIELD(sp, s128 *, 0x70) = M2C_FIELD(temp_v0_3, s128 *, 0x30);
        M2C_FIELD(var_s2, s128 *, 0x30) = multiplyMatrixVector(sp, Vector_withHeight(multiplyMatrixVector((sp + 0x40), simd_withW(simd_withW(M2C_FIELD(var_s1, s128 *, 0x30), 1.0f), 1.0f)), 0.0f));
        var_s0 = M2C_FIELD(var_s3, s128 **, 0x1D8);
        M2C_FIELD(var_s0, s128 *, 0x40) = simd_withW(M2C_FIELD(var_s4, s128 *, 0x40), 1.0f);
        var_s0 = M2C_FIELD(var_s3, s128 **, 0x1D8);
        M2C_FIELD(var_s0, s128 *, 0x70) = simd_withW(M2C_FIELD(var_s4, s128 *, 0x70), 0.0f);
        var_s0 = M2C_FIELD(var_s3, s128 **, 0x1D8);
        /* matching device: constrain the lifetime of var_s0. */
        __asm__("" : "+r"(var_s0));
        M2C_FIELD(var_s0, s128 *, 0x60) = simd_withW(M2C_FIELD(var_s4, s128 *, 0x60), 0.0f);
    }
    EntityStateMachine_update(M2C_FIELD(var_s3, s32 *, 0x1E0));
}
