/* matching device: -fforce-addr keeps the call argument separate from the object address. */
#include "common.h"
#include "name_compare.h"
#include "game/entity/HangerEntity.h"

/* The object holds a pointer to the receiver of a slot-six float query. */
typedef struct Target Target;
struct Target {
    f32 (**vt)(Target *);
};

void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
void MessagePipe_sendText(void *, const char *);
void *HangerEntity_getValueSource(void *);
extern const char D_007189A0[];

/* matching device: extract the low float from the returned vector in place. */
static inline f32 GetX(s128 x)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "0"(x));
    return f;
}

/* Moves the bar along its path: there, back and stop, or as another object of the stage says; called in every update. */
void HangerEntity_updateTime(HangerEntity *self)
{
    f32 value;
    f32 before;
    f32 *pair = (f32 *)(&self->time);
    s32 empty = 0;
    Target *target;

    if (emptyName(*(s128 *)&self->settings.clock))
        empty = emptyName(*(s128 *)((u8 *)&self->settings.clock + 16)) != 0;
    if ((u8)empty) {
        Timer_advance(pair, pair[1]);
        before = *pair;
        target = *self->motion;
        Timer_clamp(pair, 0.0f, target->vt[6](target));
        if (Timer_get(pair) == 0.0f && pair[1] < 0.0f) {
            pair[1] = 0.0f;
            MessagePipe_sendText(&self->messages[0], D_007189A0);
        }
        if (before != self->time)
            self->speed = -self->speed;
    } else {
        void *source = HangerEntity_getValueSource(self);
        Timer_set(&value, GetX(*(s128 *)(source + 0x80)));
        *pair = value;
    }
}
