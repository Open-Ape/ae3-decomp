#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ExdbTable_vtable;

/* Destructs the base of all loaded settings tables and frees the object; the real tables use the versions of their own
 * classes. */
void ExdbTable_delete(M2C_UNK **arg0) {
    *arg0 = &ExdbTable_vtable;
    operator_delete(arg0);
}
