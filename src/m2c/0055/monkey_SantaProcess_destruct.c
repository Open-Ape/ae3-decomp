#include "common.h"
#include "m2c_macros.h"

M2C_UNK SnapWatch_destruct(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_SantaProcess_vtable;

/* Destructor for the process of the Santa monkey: releases the mark of the appearance and deletes the inner process. */
void monkey_SantaProcess_destruct(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_SantaProcess_vtable;
    SnapWatch_destruct(arg0 + 0x20);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
