#include "common.h"

int entity_existsAndIsPlayer(void *);
void Timer_set(f32 *, f32);

/* Notes that the player touches the platform by setting the time since the last touch to 0. */
void EscalatorPlugin_onTouch(f32 *p, void *obj)
{
    f32 tmp[4];
    if (entity_existsAndIsPlayer(obj)) {
        Timer_set(tmp, 0.0f);
        p[2] = tmp[0];
    }
}
