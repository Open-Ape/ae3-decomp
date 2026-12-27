#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
int monkey_NetProcess_updateStep(void *arg0, void *arg1, s32 *arg2, s32 arg3);

/* Runs the current step of a net attack; at the end it notes that the monkey no longer attacks. */
int monkey_NetProcess_update(void *arg0, s32 arg1) {
    int result = monkey_NetProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);

    if (result != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return result;
}
