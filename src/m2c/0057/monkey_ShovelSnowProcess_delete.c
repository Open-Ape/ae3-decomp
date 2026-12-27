#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;

/* Ends one throw with the shovel and gives back its memory. */
void monkey_ShovelSnowProcess_delete(M2C_UNK **arg0) {
    *arg0 = &monkey_Process_vtable;
    operator_delete(arg0);
}
