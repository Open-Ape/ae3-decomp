#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_MgsProcess_vtable;

/* Deleting destructor of the process of a guard in Mesal Gear Solid: deletes the inner process and frees the memory. */
void monkey_MgsProcess_delete(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_MgsProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x38);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
