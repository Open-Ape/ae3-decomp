#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DraggableEntity.h"

f64 fptodp(f32);
void *EntityStateMachine_getStateName(void *, void **);
void drawDebugTextAt();
void PathMotion_draw(void *);
extern M2C_UNK D_00717EF8;

void DraggableEntity_draw(DraggableEntity *self)
{
    u8 buffer[0x20] __attribute__((aligned(16)));
    u8 *first;
    f64 value;
    u8 *second;
    u8 *third;
    /* matching device: hold the fourth address in s5. */
    register u8 *fourth asm("s5");

    first = &self->settings.name;
    /* matching device: compute the first address before the call. */
    __asm__("" : "+r"(first));
    PathMotion_draw(&self->path[0]);
    u8 *member = &self->settings.animation;
    second = &self->settings.model;
    third = member;
    fourth = &self->settings.path;
    /* matching device: hold the final address across the conversion. */
    __asm__("" : "+r"(fourth));
    value = fptodp(self->groundDistance);
    u8 *start = &self->settings.name;
    EntityStateMachine_getStateName(buffer, (void **)self->states);
    drawDebugTextAt(self->origin, &D_00717EF8, buffer,
                  start, second, third, fourth, value);
}
