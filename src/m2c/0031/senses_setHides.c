#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

void senses_setHides(void **arg0, s32 arg1) {
    M2C_FIELD(*arg0, s32 *, 0xC) = arg1;
}
