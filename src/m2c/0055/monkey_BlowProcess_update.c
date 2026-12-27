#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
int monkey_BlowProcess_updateStep(void *, void *, void *, s32);

/* Runs the current step of a blow; at the end it notes that the monkey no longer attacks. */
int monkey_BlowProcess_update(void *arg0, s32 arg1) {
    int result = monkey_BlowProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);

    if (result != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return result;
}
