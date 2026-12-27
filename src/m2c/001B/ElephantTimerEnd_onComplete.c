#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* When the timer fires, forwards its result and the elephant to the current continuation, which can schedule another
 * timer. */
void ElephantTimerEnd_onComplete(void *arg0, s32 arg1) {
    void ***obj = M2C_FIELD(arg0, void ****, 8);
    if (obj != NULL) {
        ((void (*)(void *, s32, s32)) **obj)(obj, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
