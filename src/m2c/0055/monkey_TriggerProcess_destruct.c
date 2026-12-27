#include "common.h"
#include "m2c_macros.h"

M2C_UNK TriggerWatch_destruct(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_TriggerProcess_vtable;

/* Ends the behaviour of a monkey that waits for a trigger, with the watch for the trigger and the process that it has
 * started. */
void monkey_TriggerProcess_destruct(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_TriggerProcess_vtable;
    TriggerWatch_destruct(arg0 + 0x10);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
