#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);

/* Creates the two options for depth test and depth writing; copy of the constructor for derived classes, never called. */
void DbgDraw_construct_base(void **arg0) {
    *arg0 = operator_new(2);
}
