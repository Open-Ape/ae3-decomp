#include "common.h"
#include "m2c_macros.h"

M2C_UNK AimList_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK CatchList_vtable;

/* Deletes the catch targets and frees both the pointer array and the list object. */
void CatchList_delete(M2C_UNK **arg0) {
    *arg0 = &CatchList_vtable;
    AimList_destruct_base(arg0);
    operator_delete(arg0);
}
