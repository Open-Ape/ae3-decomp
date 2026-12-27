#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK Order_vtable;

/* Ends a path order of a level script; it owns nothing that has to be freed. */
void OrderPathReplay_destruct(M2C_UNK **arg0) {
    *arg0 = &Order_vtable;
}
