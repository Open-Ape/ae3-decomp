#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerDie_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK PlayerDieDrown_vtable;

/* Ends the drowning state and frees its memory. */
void PlayerDieDrown_delete(M2C_UNK **arg0) {
    *arg0 = &PlayerDieDrown_vtable;
    PlayerDie_destruct_base(arg0);
    operator_delete(arg0);
}
