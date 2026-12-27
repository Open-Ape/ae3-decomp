#include "common.h"
#include "m2c_macros.h"
#include "game/entity/StrDemoLauncherEntity.h"

M2C_UNK operator_delete();
M2C_UNK StrDemoEvent_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK Trigger_vtable;
extern M2C_UNK StrDemoLauncherEntity_vtable;

void StrDemoLauncherEntity_delete(StrDemoLauncherEntity *self) {
    M2C_UNK **var_s0;

    self->vtable = &StrDemoLauncherEntity_vtable;
    var_s0 = self;
    self->triggerMethods = &Trigger_vtable;
    StrDemoEvent_destruct(&self->demoMethods);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
