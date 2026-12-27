#include "common.h"
#include "game/entity/CounterSwitchEntity.h"

f32 Timer_get(f32 *);

s32 CounterSwitchEntity_onHit(CounterSwitchEntity *self) {
    f32 *timer = (f32 *)(&self->hitTime);
    s32 result;
    if (Timer_get(timer) > 0.5f) {
        *(s32 *)&self->swingTime = *(s32 *)&self->hitTime = 0;
        result = self->hit = 1;
    } else {
        result = 0;
    }
    return result;
}
