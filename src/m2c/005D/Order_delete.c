#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Order_vtable;

/* Destroys the base part of an order of a level script and frees the memory. */
void Order_delete(M2C_UNK **arg0) {
    *arg0 = &Order_vtable;
    operator_delete(arg0);
}
