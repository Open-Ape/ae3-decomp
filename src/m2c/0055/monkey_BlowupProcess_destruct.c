#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_BlowupProcess_vtable;
extern M2C_UNK monkey_BlowupProcess_vtable;

/* Ends the behaviour of a monkey that is blown into the air; deletes the process that it has started as well. */
void monkey_BlowupProcess_destruct(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_BlowupProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 16);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
