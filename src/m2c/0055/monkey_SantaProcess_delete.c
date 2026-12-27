#include "common.h"
#include "m2c_macros.h"

M2C_UNK SnapWatch_destruct();
M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_SantaProcess_vtable;

/* Deleting destructor for the process of the Santa monkey: releases the mark of the appearance and deletes the inner
 * process and frees the memory. */
void monkey_SantaProcess_delete(M2C_UNK **arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_SantaProcess_vtable;
    SnapWatch_destruct((u8 *)arg0 + 0x20);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
