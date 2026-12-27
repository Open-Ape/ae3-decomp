#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_NormalProcess_vtable;

/* Ends the normal behaviour of a monkey, with parry and running process, and gives back its memory. */
void monkey_NormalProcess_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_NormalProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, M2C_UNK ***, 0x90);
    if (temp_t6 != NULL) {
        *temp_t6 = NULL;
        operator_delete(temp_t6);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x28);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
