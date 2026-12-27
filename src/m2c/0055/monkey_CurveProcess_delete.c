#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;

/* Ends a walk along a curve and gives back its memory. */
void monkey_CurveProcess_delete(M2C_UNK **arg0) {
    *arg0 = &monkey_Process_vtable;
    operator_delete(arg0);
}
