#include "m2c_ee_packed.h"

extern s128 D_00745200[3];

void func_003824F8(int init, int priority) {
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_00745200[0] = m2c_ee_vec4_bits(-15.573f, 0, -15.039f, 1);
        D_00745200[1] = m2c_ee_vec4_bits(-5.967f, 0, -20.810f, 1);
        D_00745200[2] = m2c_ee_vec4_bits(-21.006f, 0, -5.237f, 1);
    }
}
