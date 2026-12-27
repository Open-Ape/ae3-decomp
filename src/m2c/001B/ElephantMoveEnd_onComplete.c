#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* When either move finishes, forwards the result and the elephant to the continuation selected for that move, if any. */
void ElephantMoveEnd_onComplete(void *arg0, s32 arg1) {
    void ***p = M2C_FIELD(arg0, void ****, 8);
    if (p != NULL) {
        ((void (*)(void *, s32, s32))**p)(p, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
