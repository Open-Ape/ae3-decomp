#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

typedef struct { f32 t; } Timer;

void **entities_findByName();
void Timer_set(Timer *, f32);
extern s128 D_0071B200; /* Sets the time of the animation in proportion to how far the roller handle is turned; at the start if there is no
 * handle. */
/* "Trigger" */

void State_rolleranim_onUpdate(void *arg0) {
    void *o = M2C_FIELD(arg0, void **, 0x14);
    Timer *timer = (Timer *)((u8 *)o + 0x650);
    f32 *rate = (f32 *)((u8 *)o + 0x710);
    Entity *v;
    f32 f;
    Timer tmp;

    v = entities_findByName((u8 *)o + 0x180);
    if (v != NULL) {
        f = ((TriggerPart *)v->vtable->query(v, D_0071B200))->value;
    } else {
        f = 0.0f;
    }
    Timer_set(&tmp, *rate * f);
    *timer = tmp;
}
