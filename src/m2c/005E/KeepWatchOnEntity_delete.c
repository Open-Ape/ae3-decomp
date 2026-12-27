#include "common.h"
#include "m2c_macros.h"

void operator_delete(void *);
extern void *Entity_vtable[];
extern void *Trigger_vtable[];

void KeepWatchOnEntity_delete(void *arg0) {
    M2C_FIELD(arg0, void **, 0xA0) = Trigger_vtable;
    M2C_FIELD(arg0, void **, 0) = Entity_vtable;
    operator_delete(arg0);
}
