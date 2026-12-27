#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Is called when the timer of the elephant's gun is over and runs the continuation that the current state has set, if
 * there is one. */
void GunpodTimerEnd_onComplete(void *arg0, s32 arg1) {
    void ***p = M2C_FIELD(arg0, void ****, 8);
    if (p != NULL) {
        ((void (*)(void *, s32, s32))**p)(p, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
