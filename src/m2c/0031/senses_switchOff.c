#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

void senses_switchOff(void **arg0) {
    M2C_FIELD(*arg0, s8 *, 9) = 0;
}
