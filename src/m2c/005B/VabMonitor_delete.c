#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK VabMonitor_vtable;

/* Destroys the debug page for sound effects and gives back its memory. */
void VabMonitor_delete(M2C_UNK **arg0) {
    *arg0 = &VabMonitor_vtable;
    CTask_destruct_base(arg0);
    operator_delete(arg0);
}
