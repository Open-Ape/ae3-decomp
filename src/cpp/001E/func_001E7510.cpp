/* Puts a text at a place that is given in parts of the screen. */
#include "screen_layout.h"

/* matching device: a class with a destructor. The clean-up of the vector follows the call, so it is no tail call. */
struct Vec {
    s128 v;
    Vec(f32 x, f32 y, f32 z, f32 w) { v = m2c_ee_vec4_bits(x, y, z, w); }
    ~Vec() {}
};

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: read the low word as a float. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }

void func_001E7510(void *label, s128 place) throw()
{
    SET_LABEL_PLACE(label, Vec(512.0f * getX(place), D_00649DC4 * getY(place), 0.0f, 0.0f).v, 1);
}
