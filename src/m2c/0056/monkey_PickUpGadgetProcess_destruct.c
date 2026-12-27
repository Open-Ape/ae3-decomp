#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_PickUpGadgetProcess_vtable;

/* Destructor for the process of the picking up of a dropped gadget: deletes the inner process. */
void monkey_PickUpGadgetProcess_destruct(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_PickUpGadgetProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
