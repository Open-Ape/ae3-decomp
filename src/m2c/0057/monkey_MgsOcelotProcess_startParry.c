#include "common.h"
#include "m2c_macros.h"

/* The player strikes at the Ocelot monkey: asks the inner process whether it dodges. */
s32 monkey_MgsOcelotProcess_startParry(void *arg0, s32 arg1, s32 arg2) {
    void **p = M2C_FIELD(arg0, void ***, 8);
    if (p != NULL) {
        return M2C_FIELD(*p, s32 (**)(void **, s32, s32), 0x10)(p, arg1, arg2);
    }
    return arg2;
}
