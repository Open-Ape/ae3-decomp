#include "common.h"
#include "m2c_macros.h"

M2C_UNK ApeFistChar_destruct_base(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK ApeFistPlayer_vtable;

/* Ends a player's ape of Ape Fist and frees its memory. */
void ApeFistPlayer_delete(M2C_UNK **arg0) {
    *arg0 = &ApeFistPlayer_vtable;
    ApeFistChar_destruct_base(arg0);
    operator_delete(arg0);
}
