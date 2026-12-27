#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
void ApeFistChar_destruct_base(void *);
extern M2C_UNK ApeFistComputer_vtable;

/* Ends a computer fighter of Ape Fist and frees its memory. */
void ApeFistComputer_delete(M2C_UNK **arg0) {
    *arg0 = &ApeFistComputer_vtable;
    ApeFistChar_destruct_base(arg0);
    operator_delete(arg0);
}
