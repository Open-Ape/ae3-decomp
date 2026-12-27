#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Forwards animation completion to the registered callback with the shield machine if a callback is installed. */
void enemy_ShieldAnimEnd_onComplete(void *arg0, s32 arg1) {
    void (***obj)(void *, s32, s32);

    obj = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (obj != NULL) {
        (**obj)(obj, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
