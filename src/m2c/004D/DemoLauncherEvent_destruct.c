#include "common.h"

void DemoCameraPlayer_destruct();
extern void *ModelEvent_vtable;
extern void *DemoLauncherEvent_vtable;

/* Destroys the event of a demo launcher and removes its camera if there is one. */
void DemoLauncherEvent_destruct(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &DemoLauncherEvent_vtable;
    DemoCameraPlayer_destruct((u8 *)arg0 + 0x340);
    *var_s0 = &ModelEvent_vtable;
    return;
}
