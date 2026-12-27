#include "common.h"
#include "m2c_macros.h"

M2C_UNK AreaPath_destruct();
M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_MgsHuntProcess_vtable;

/* Deleting destructor of the hunt of a guard: frees the planned path, the inner process and the memory. */
void monkey_MgsHuntProcess_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_MgsHuntProcess_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x1C);
    if (temp_s0 != NULL) {
        AreaPath_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
