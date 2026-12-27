#include "common.h"
#include "m2c_macros.h"
f32 cosf(f32);
f32 sinf(f32);

static inline f32 EE_msubb(f32 acc, f32 a, f32 b) { return acc - a * b; }
/* Converts three angles in radians, around x, y and z, into a quaternion. No caller in the game. */
void I3dQuaternion_fromEuler(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;

    temp_f20 = M2C_FIELD(arg1, f32 *, 8) * 0.5f;
    temp_f23 = sinf(temp_f20);
    temp_f22 = cosf(temp_f20);
    temp_f20_2 = M2C_FIELD(arg1, f32 *, 4) * 0.5f;
    temp_f25 = sinf(temp_f20_2);
    temp_f24 = cosf(temp_f20_2);
    temp_f20_3 = M2C_FIELD(arg1, f32 *, 0) * 0.5f;
    temp_f21 = sinf(temp_f20_3);
    temp_f0 = cosf(temp_f20_3);
    temp_f3 = temp_f21 * temp_f24;
    temp_f2 = temp_f0 * temp_f25;
    temp_f0_2 = temp_f0 * temp_f24;
    temp_f21_2 = temp_f21 * temp_f25;
    M2C_FIELD(arg0, f32 *, 0) = EE_msubb((f32) (temp_f3 * temp_f22), temp_f2, temp_f23);
    temp_f2_2 = EE_msubb((f32) (temp_f2 * temp_f22), temp_f3, temp_f23);
    temp_f1 = EE_msubb((f32) (temp_f0_2 * temp_f23), temp_f21_2, temp_f22);
    M2C_FIELD(arg0, f32 *, 4) = temp_f2_2;
    temp_f0_3 = EE_msubb((f32) (temp_f0_2 * temp_f22), temp_f21_2, temp_f23);
    M2C_FIELD(arg0, f32 *, 8) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f0_3;
}
