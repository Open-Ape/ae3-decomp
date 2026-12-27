#include "common.h"
#include "m2c_macros.h"

/* The player strikes during the behaviour of a monkey that is blown into the air: asks the process that it has started
 * whether the monkey dodges. */
s32 monkey_BlowupProcess_startParry(void *arg0, s32 arg1, s32 arg2) {
    void **p = M2C_FIELD(arg0, void ***, 16);
    if (p != NULL) {
        return M2C_FIELD(*p, s32 (**)(void **, s32, s32), 0x10)(p, arg1, arg2);
    }
    return arg2;
}
