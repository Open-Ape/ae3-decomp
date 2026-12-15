#include "common.h"
#include "m2c_ee_packed.h"

extern "C" void func_001B5CE0(s128 *v, f32 h, f32 w)
{
    f32 bottom = -5.0f;
    f32 top = h + bottom;
    f32 s = w * 0.5f;
    v[0] = m2c_ee_vec4_bits(-10.0f, -10.0f, bottom, 0.0f);
    v[1] = m2c_ee_vec4_bits(10.0f, -10.0f, bottom, 0.0f);
    v[2] = m2c_ee_vec4_bits(-10.0f, 10.0f, bottom, 0.0f);
    v[3] = m2c_ee_vec4_bits(10.0f, 10.0f, bottom, 0.0f);
    v[4] = m2c_ee_vec4_bits(-s, -s, top, 0.0f);
    v[5] = m2c_ee_vec4_bits(s, -s, top, 0.0f);
    v[6] = m2c_ee_vec4_bits(-s, s, top, 0.0f);
    v[7] = m2c_ee_vec4_bits(s, s, top, 0.0f);
}
