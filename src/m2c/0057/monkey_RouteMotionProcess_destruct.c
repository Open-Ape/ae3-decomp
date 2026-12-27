#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_RouteMotionProcess_vtable;

/* Ends the motions of a route point; deletes the process that it has started as well. */
void monkey_RouteMotionProcess_destruct(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_RouteMotionProcess_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_Process_vtable;
}
