#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_DanceWaitProcess_vtable;

/* Destructor for the process of the waiting and dancing monkey: releases the handle of the object it touches and
 * deletes the inner process. */
void monkey_DanceWaitProcess_destruct(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_DanceWaitProcess_vtable;
    EntityHandle_destruct(arg0 + 0x30);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
