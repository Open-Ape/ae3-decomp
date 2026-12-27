#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DemoLauncherEntity.h"

M2C_UNK EntityStateMachineHandle_destruct();
M2C_UNK operator_delete();
M2C_UNK DemoCameraPlayer_destruct();
M2C_UNK DemoLauncherTrigger_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ModelEvent_vtable;
extern M2C_UNK DemoLauncherEntity_vtable;
extern M2C_UNK DemoLauncherEvent_vtable;

void DemoLauncherEntity_delete(DemoLauncherEntity *self) {
    s32 var_s0;
    void *var_s1;

    var_s1 = self;
    self->vtable = &DemoLauncherEntity_vtable;
    var_s0 = (s32)self->states;
    if (var_s0 != 0) {
        EntityStateMachineHandle_destruct(var_s0);
        operator_delete(var_s0);
    }
    M2C_FIELD(var_s1, M2C_UNK **, 0x460) = &DemoLauncherEvent_vtable;
    DemoCameraPlayer_destruct(var_s1 + 0x7A0);
    M2C_FIELD(var_s1, M2C_UNK **, 0x460) = &ModelEvent_vtable;
    DemoLauncherTrigger_destruct(var_s1 + 0x58);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete((s32) var_s1);
}
