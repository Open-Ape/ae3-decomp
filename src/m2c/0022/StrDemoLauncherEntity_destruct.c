#include "common.h"
#include "m2c_macros.h"
#include "game/entity/StrDemoLauncherEntity.h"

M2C_UNK StrDemoEvent_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK Trigger_vtable;
extern M2C_UNK StrDemoLauncherEntity_vtable;

void StrDemoLauncherEntity_destruct(StrDemoLauncherEntity *self) {
    self->vtable = &StrDemoLauncherEntity_vtable;
    self->triggerMethods = &Trigger_vtable;
    StrDemoEvent_destruct(&self->demoMethods);
    self->vtable = &Entity_vtable;
}
