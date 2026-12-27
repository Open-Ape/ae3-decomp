#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

/* How far the floating platform has sunk, as the mean of the springs at its four edges. */
s128 FloatFlorePlugin_getSinkOffset(void *arg0) {
    f32 *var_a0;
    f32 var_f1;
    s32 var_t7;

    var_f1 = 0.0f;
    var_a0 = arg0 + 0xC;
    var_t7 = 3;
    do {
        var_t7 -= 1;
        var_f1 += *var_a0;
        var_a0 += 8;
    } while (var_t7 >= 0);
    return m2c_ee_ppacw(m2c_ee_ppacw_bits(0, 0), m2c_ee_ppacw_bits(-(var_f1 * 0.25f), 0));
}
