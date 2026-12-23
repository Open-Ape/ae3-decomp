#include "game/entity/AttrVolSwitchEntity.h"
#include "m2c_ee_packed.h"

struct Sample { s128 rows[7]; };

/* Two sampled transforms are drawn in different colors after the timer updates. */
extern "C" {
extern const char D_00715900[];
void Timer_advance(f32 *, f32);
void func_0037A6FC(f32 *, f32);
void func_00379864(Sample *);
void func_00379E50(Sample *, Sample *);
void func_0037A1CC(Sample *);
void func_00379EF8(Sample *, s128, s32);
void func_0037A598(s128, const char *, ...);

void AttrVolSwitchEntity_draw(AttrVolSwitchEntity *self)
{
    s32 count = 2;
    do {
        Timer_advance(&self->f470, 1.0f);
        func_0037A6FC(&self->f470, 1.0f);
    } while (--count >= 0);

    /* matching device: pack the four color lanes in EE general registers. */
    Sample sample;
    func_00379864(&sample);
    func_00379E50(&sample, (Sample *)self->now);
    func_0037A1CC(&sample);
    func_00379EF8(&sample, m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 1.0f), 0);
    func_00379E50(&sample, (Sample *)self->before);
    func_0037A1CC(&sample);
    func_00379EF8(&sample, m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), 0);
    func_0037A598((s128 &)self->now->position, D_00715900, &self->settings.name, &self->settings.model, &self->settings.animation,
                  &self->settings.top, &self->settings.bottom, self->level, self->levelCount);
}
}
