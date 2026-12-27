#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_OutlawProcess_vtable;

/* Destroys the behaviour of the outlaw with its inner action and frees the memory. */
void monkey_OutlawProcess_delete(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_OutlawProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
    operator_delete(arg0);
}
