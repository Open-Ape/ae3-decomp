#include "common.h"
#include "game/entity/parts.h"
#include "game/entity/SaruCar2Entity.h"

typedef struct Key Key;

Entity *entities_find(const Key *);
extern s128 D_007199D0; /* "Trigger" */

/* matching device: use the EE maximum instruction for a single-precision clamp. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Moves the car on along its path by its present step and starts again at the beginning after the end; first thing in
 * each update. */
void SaruCar2Entity_advanceOnPath(SaruCar2Entity *self)
{
    f32 step;
    f32 pos;
    f32 limit;
    u8 active;
    Entity *entry;

    if (self->active) {
        step = self->f1B0 * self->fBF8;
    } else {
        step = self->f1B0;
    }
    entry = entities_find((const Key *)(&self->settings.jumpTrigger));
    if (entry) {
        TriggerPart *trigger = entry->vtable->query(entry, D_007199D0);
        if (trigger) {
            __asm__ volatile(""); /* matching device: preserve the null-test branch direction. */
            active = trigger->on;
        } else {
            active = 0;
        }
    } else {
        active = 0;
    }
    if (active) {
        step = Max(step, 0.026f);
    }

    pos = self->pathTime + step;
    self->pathTime = pos;
    if (pos < 0.0f) {
        self->pathTime = pos + self->duration;
    }
    pos = self->pathTime;
    limit = self->duration;
    if (limit < pos) {
        self->pathTime = pos - limit;
    }
}
