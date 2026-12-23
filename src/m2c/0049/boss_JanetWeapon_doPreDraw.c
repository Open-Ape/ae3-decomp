#include "common.h"
#include "m2c_macros.h"

void func_00285EEC(s128, M2C_UNK, f32, f32);

void boss_JanetWeapon_doPreDraw(void *arg0) {
    s128 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s128 *, 0x130);
    M2C_FIELD(arg0, s128 *, 0x30) = temp_a0;
    func_00285EEC(temp_a0, 0, 10.0f, 20.0f);
}
