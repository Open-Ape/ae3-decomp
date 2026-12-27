#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK monkey_Process_vtable;

/* Ends the behaviour that does nothing; there is nothing to release. */
void monkey_NothingProcess_destruct(M2C_UNK **arg0) {
    *arg0 = &monkey_Process_vtable;
}
