#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **entities_findByName();
extern s128 D_007176B0; /* Sets the trigger of the named object in the first frame and ends the order when the delay in frames is over. */
/* "Trigger" */

s32 OrderTrigAccess_run(void *arg0) {
    TriggerPart *trigger;
    Entity *entity;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(var_s0, s32 *, 0x78) == 0) {
        entity = entities_findByName(arg0 + 0x50);
        trigger = entity->vtable->query(entity, D_007176B0);
        trigger->vtable->set(trigger, M2C_FIELD(var_s0, PartBool *, 0x70));
    }
    return M2C_FIELD(var_s0, s32 *, 0x78)++ >= M2C_FIELD(var_s0, s32 *, 0x74);
}
