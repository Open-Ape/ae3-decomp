#include "game/entity/StrDemoLauncherEntity.h"
/* Destructor body: installs the class tables, releases the part at +0x60 and falls back to the base table.
   StrDemoLauncherEntity_destruct is a second copy of the same code. */
extern char StrDemoLauncherEntity_vtable[];
extern char Trigger_vtable[];
extern char Entity_vtable[];
void StrDemoEvent_destruct(void *);

void StrDemoLauncherEntity_destruct_base(StrDemoLauncherEntity *p) {
    p->vtable = StrDemoLauncherEntity_vtable;
    p->triggerMethods = Trigger_vtable;
    StrDemoEvent_destruct(&p->demoMethods);
    p->vtable = Entity_vtable;
}
