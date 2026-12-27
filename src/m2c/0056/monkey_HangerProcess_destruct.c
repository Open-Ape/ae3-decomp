#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_HangerProcess_vtable;

/* Deletes the hanging action of a monkey that hangs from an object. */
void monkey_HangerProcess_destruct(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_HangerProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0xC);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
