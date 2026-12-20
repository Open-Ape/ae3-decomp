#include "common.h"
#include "m2c_ee_packed.h"

/* Two sampled transforms are drawn in different colors after the timer updates. */
struct Sample { s128 rows[7]; };
struct Object {
    u8 pad[0x3E0];
    Sample *first, *second;
    u8 pad3E8[0x88];
    f32 timer;
    u8 pad474[0x1CC];
    s32 a, b;
};

extern "C" {
extern const char D_00715900[];
void func_0037A738(f32 *, f32);
void func_0037A6FC(f32 *, f32);
void func_00379864(Sample *);
void func_00379E50(Sample *, Sample *);
void func_0037A1CC(Sample *);
void func_00379EF8(Sample *, s128, s32);
void func_0037A598(s128, const char *, ...);

void func_005BB218(Object *self)
{
    s32 count = 2;
    do {
        func_0037A738(&self->timer, 1.0f);
        func_0037A6FC(&self->timer, 1.0f);
    } while (--count >= 0);

    /* matching device: pack the four color lanes in EE general registers. */
    Sample sample;
    func_00379864(&sample);
    func_00379E50(&sample, self->first);
    func_0037A1CC(&sample);
    func_00379EF8(&sample, m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 1.0f), 0);
    func_00379E50(&sample, self->second);
    func_0037A1CC(&sample);
    func_00379EF8(&sample, m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), 0);
    u8 *data = self->pad;
    func_0037A598(self->first->rows[0], D_00715900, data + 0xB0, data + 0xF0, data + 0x110,
                  data + 0x130, data + 0x150, self->b, self->a);
}
}
