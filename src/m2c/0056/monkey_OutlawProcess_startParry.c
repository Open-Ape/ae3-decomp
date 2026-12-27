#include "common.h"
#include "m2c_macros.h"

/* Passes a request for a parry on to what the outlaw is just doing. */
s32 monkey_OutlawProcess_startParry(void *arg0, s32 arg1, s32 arg2) {
    void **p = M2C_FIELD(arg0, void ***, 16);
    if (p != NULL) {
        return M2C_FIELD(*p, s32 (**)(void **, s32, s32), 0x10)(p, arg1, arg2);
    }
    return arg2;
}
