#include "common.h"
#include "game/entity/ScalesEntity.h"

void EntityStateMachine_update(void **);
void Timer_advance(f32 *, f32);

void ScalesEntity_update(ScalesEntity *self)
{
    f32 position, target;
    f32 *state;
    s32 count;

    Timer_advance((f32 *)(&self->animationTime), 1.0f);
    Timer_advance((f32 *)(&self->time), 1.0f);
    EntityStateMachine_update(self->states);
    position = self->height;
    /* matching device: read the target before copying the base for the loop. */
    register f32 *base asm("t7") = (f32 *)(&self->height);
    __asm__("lwc1 %0,12(%2)\n\tmove %1,%2"
            : "=f"(target), "=&r"(state) : "r"(base), "m"(base[3]));
    /* matching device: reuse the old base register for the three-step countdown. */
    register s32 initial asm("t7") = 2;
    __asm__("" : "+r"(initial));
    count = initial;
    do {
        count--;
        f32 step = (target - position) * 0.016666666f;
        /* matching device: keep the step store before the damped velocity store. */
        f32 velocity = *(volatile f32 *)&state[1] + step;
        *(volatile f32 *)&state[2] = step;
        position += velocity;
        state[1] = velocity * 0.96f;
    } while (count >= 0);
    state[0] = position;
}
