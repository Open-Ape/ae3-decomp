#include "common.h"
#include "m2c_macros.h"

M2C_UNK thief_initStatics(M2C_UNK, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Requests initialization of the thief's static names and motion options at startup. */
void thief_runInitStatics(void) {
    thief_initStatics(1, 0xFFFF);
}
