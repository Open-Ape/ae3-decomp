#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Notes which state the fighter should take next and which variant of it (direction or attack); the running state
 * accepts it when it allows a change. */
void ApeFistChar_requestState(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x2A8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x2AC) = arg2;
}
