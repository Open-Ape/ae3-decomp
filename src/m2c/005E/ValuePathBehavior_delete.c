#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK ValuePathBehavior_vtable;

/* Destroys and frees the way of moving that follows the value of another object. */
void ValuePathBehavior_delete(M2C_UNK **arg0) {
    *arg0 = &ValuePathBehavior_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
