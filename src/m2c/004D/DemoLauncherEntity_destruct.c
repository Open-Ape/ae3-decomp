#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DemoLauncherEntity.h"

M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK *);
M2C_UNK operator_delete(M2C_UNK *);
M2C_UNK DemoCameraPlayer_destruct(void *);
M2C_UNK DemoLauncherTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK ModelEvent_vtable;
extern M2C_UNK DemoLauncherEntity_vtable;
extern M2C_UNK DemoLauncherEvent_vtable;

void DemoLauncherEntity_destruct(DemoLauncherEntity *self) {
    M2C_UNK *temp_s0;

    self->vtable = &DemoLauncherEntity_vtable;
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    *(M2C_UNK **)&self->demo = &DemoLauncherEvent_vtable;
    DemoCameraPlayer_destruct(&self->demo[832]);
    *(M2C_UNK **)&self->demo = &ModelEvent_vtable;
    DemoLauncherTrigger_destruct(&self->triggerMethods);
    self->vtable = &Entity_vtable;
}
