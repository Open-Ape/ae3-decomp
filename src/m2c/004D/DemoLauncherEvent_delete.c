#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
void DemoCameraPlayer_destruct();
extern void *ModelEvent_vtable;
extern void *DemoLauncherEvent_vtable;

/* Destroys and frees the event of a demo launcher. */
void DemoLauncherEvent_delete(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &DemoLauncherEvent_vtable;
    DemoCameraPlayer_destruct((u8 *)arg0 + 0x340);
    *var_s0 = &ModelEvent_vtable;
    operator_delete(var_s0);
    return;
}
