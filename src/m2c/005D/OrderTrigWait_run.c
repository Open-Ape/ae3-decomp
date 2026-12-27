#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **entities_findByName();
extern s128 D_007176B0; /* Looks each frame whether the trigger of the named object has the wanted state, and ends the order then; it waits
 * while the object is missing. */
/* "Trigger" */

u8 OrderTrigWait_run(void *arg0) {
    u8 var_s0;
    Entity *entity;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = 0;
    entity = entities_findByName(arg0 + 0x50);
    if (entity != NULL) {
        var_s0 = M2C_FIELD(var_s1, u8 *, 0x70);
        var_s0 ^= ((TriggerPart *)entity->vtable->query(entity, D_007176B0))->on;
        var_s0 = var_s0 == 0;
    }
    return var_s0;
}
