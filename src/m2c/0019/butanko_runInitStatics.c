#include "common.h"
#include "m2c_macros.h"

M2C_UNK butanko_initStatics(M2C_UNK, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Requests initialization of Butanko's static names and motion options at startup. */
void butanko_runInitStatics(void) {
    butanko_initStatics(1, 0xFFFF);
}
