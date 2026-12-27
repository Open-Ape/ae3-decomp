#include "common.h"
#include "m2c_macros.h"

M2C_UNK TriggerWatch_destruct(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_RouteWaitTriggerProcess_vtable;

/* Ends the route action !wait_trigger; deletes the process that it has started as well. */
void monkey_RouteWaitTriggerProcess_destruct(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_RouteWaitTriggerProcess_vtable;
    TriggerWatch_destruct(arg0 + 0x14);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
