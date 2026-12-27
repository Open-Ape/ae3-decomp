#include "game/entity/AttrVolSwitchEntity.h"
#include "m2c_ee_packed.h"

struct Sample { s128 rows[7]; };

/* Two sampled transforms are drawn in different colors after the timer updates. */
extern "C" {
extern const char D_00715900[];
void Timer_advance(f32 *, f32);
void Timer_wrap(f32 *, f32);
void EntityTransform_construct(Sample *);
void EntityTransform_copyPlacement(Sample *, Sample *);
void EntityTransform_makeMatrix(Sample *);
void EntityTransform_drawBox(Sample *, s128, s32);
void drawDebugTextAt(s128, const char *, ...);

void AttrVolSwitchEntity_draw(AttrVolSwitchEntity *self)
{
    s32 count = 2;
    do {
        Timer_advance(&self->f470, 1.0f);
        Timer_wrap(&self->f470, 1.0f);
    } while (--count >= 0);

    /* matching device: pack the four color lanes in EE general registers. */
    Sample sample;
    EntityTransform_construct(&sample);
    EntityTransform_copyPlacement(&sample, (Sample *)self->now);
    EntityTransform_makeMatrix(&sample);
    EntityTransform_drawBox(&sample, m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 1.0f), 0);
    EntityTransform_copyPlacement(&sample, (Sample *)self->before);
    EntityTransform_makeMatrix(&sample);
    EntityTransform_drawBox(&sample, m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), 0);
    drawDebugTextAt(self->now->position, D_00715900, &self->settings.name, &self->settings.model, &self->settings.animation,
                  &self->settings.top, &self->settings.bottom, self->level, self->levelCount);
}
}
