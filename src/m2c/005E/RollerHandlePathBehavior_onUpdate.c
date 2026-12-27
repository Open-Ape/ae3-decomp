#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **entities_findByName();
void PathMotion_getDriver(void *, void *);
void PathMotion_moveToTime(void *, f32);
extern s128 D_0071A0A0; /* "Trigger" */

void RollerHandlePathBehavior_onUpdate(void *arg0) {
    s128 buf[2];
    Entity *v;
    TriggerPart *r;

    PathMotion_getDriver(buf, M2C_FIELD(arg0, void **, 0x14));
    v = entities_findByName(buf);
    if (v != NULL) {
        r = v->vtable->query(v, D_0071A0A0);
        if (r != NULL) {
            f32 t = r->value;
            PathMotion_moveToTime(M2C_FIELD(arg0, void **, 0x14), t);
        }
    }
}
