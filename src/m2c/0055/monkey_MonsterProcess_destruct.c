#include "common.h"
#include "m2c_macros.h"

M2C_UNK TriggerWatch_destruct(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_MonsterProcess_vtable;

/* Destructor for the process of the giant monkey: releases the trigger watch and deletes the inner process. */
void monkey_MonsterProcess_destruct(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_MonsterProcess_vtable;
    TriggerWatch_destruct(arg0 + 0x1C);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
