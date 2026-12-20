#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -fno-optimize-sibling-calls preserves the last call and return. */
struct Source {
    u8 pad[8];
    void *object;
};

extern "C" {
void func_003547F0(void *, s128, f32);
void func_00354A88(void *, s128);
void func_003549FC(void *, f32);
void func_00354A7C(void *, f32);

/* The four calls appear to set offsets relative to the same object. */
void func_00585058(Source *self)
{
    void *object = self->object;
    /* matching device: pack the four lanes in general registers. */
    f32 extent = 3.0f;
    func_003547F0(object, m2c_ee_vec4_bits(0.0f, 0.3f, -3.0f, 0.0f), 0.5f);
    func_003547F0(object, m2c_ee_vec4_bits(0.0f, 0.2f, extent, 0.0f), 0.5f);
    func_003547F0(object, m2c_ee_vec4_bits(-3.0f, 0.1f, 0.0f, 0.0f), 0.5f);
    func_003547F0(object, m2c_ee_vec4_bits(extent, 0.4f, 0.0f, 0.0f), 0.5f);
    func_00354A88(object, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f));
    func_003549FC(object, 0.8f);
    func_00354A7C(object, extent);
}
}
