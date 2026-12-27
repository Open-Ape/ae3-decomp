#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void SwimGauge_show(void *, f32);
f32 simd_getY();
u128 Vector_withHeight(u128, f32);
M2C_UNK **SwimGauge_get(s32);

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)

/* While waiting for the restart, sets the drowned player moving upward at three units per second and shows the empty
 * air gauge. */
/* matching device: keep the original scheduling before allocation and retain the final call. */
void PlayerDieDrown_act(void *arg0) {
    /* matching device: reuse t7 for the height and the lower pair. */
    register f32 height asm("t7") = 3.0f;

    f32 zero = 0.0f;
    f32 temp_f0;
    s128 temp_s0;
    s128 temp_v0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    temp_s0 = EE_ppacw(EE_ppacw(zero, zero), EE_ppacw(height, zero));

    temp_v0 = Vector_withHeight(temp_s0, zero);
    M2C_FIELD(temp_s1, s128 *, 0x220) = temp_v0;
    M2C_FIELD(temp_s1, s128 *, 0x210) = temp_v0;
    M2C_FIELD(temp_s1, s128 *, 0x230) = temp_v0;
    M2C_FIELD(temp_s1, f32 *, 0x204) = zero;
    M2C_FIELD(temp_s1, f32 *, 0x200) = zero;
    temp_f0 = simd_getY(temp_s0);
    M2C_FIELD(temp_s1, f32 *, 0x250) = temp_f0;
    M2C_FIELD(temp_s1, f32 *, 0x24C) = temp_f0;
    M2C_FIELD(temp_s1, f32 *, 0x254) = temp_f0;
    M2C_FIELD(temp_s1, f32 *, 0x240) = zero;
    M2C_FIELD(temp_s1, f32 *, 0x244) = zero;
    SwimGauge_show(SwimGauge_get(0), zero);
}
