#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Order_vtable;

/* Destroys a path order of a level script and frees its memory. */
void OrderPathReplay_delete(M2C_UNK **arg0) {
    *arg0 = &Order_vtable;
    operator_delete(arg0);
}
