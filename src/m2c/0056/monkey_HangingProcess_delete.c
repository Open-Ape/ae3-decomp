#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct(void *);
M2C_UNK operator_delete(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_HangingProcess_vtable;

/* Deleting destructor of the process of a hanging monkey: releases the thing it hangs on, deletes the inner process
 * and frees the memory. */
void monkey_HangingProcess_delete(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_HangingProcess_vtable;
    EntityHandle_destruct(arg0 + 0x20);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
