#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

Entity *getTrapSingle();
extern s128 D_00710E20; /* Returns a nearby unheld bar only if touched within the last 0.1 seconds and released at least 0.5 seconds ago. */
/* "iTrapTracker" */

void *BarPart_getIfInReach(BarPart *bar) {
    f32 now;
    Entity *entity;
    void *var_v0;

    now = 0.0f;
    if (getTrapSingle() != NULL) {
        entity = getTrapSingle();
        now = ((TrapTrackerPart *)entity->vtable->query(entity, D_00710E20))->time;
    }
    var_v0 = NULL;
    if (!((now - bar->releaseTime) < 0.5f) && !((now - bar->touchTime) > 0.1f) && (bar->near != 0)) {
        var_v0 = (bar->held == 0) ? bar : NULL;
    }
    return var_v0;
}
