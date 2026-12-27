#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

s128 senses_getTarget(void **arg0) {
    return M2C_FIELD(*arg0, s128 *, 0x20);
}
