#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Forwards the completed vibration action and its owner to the registered continuation, if present. */
void ButankoVibrationEnd_onComplete(void *arg0, s32 arg1) {
    void (***obj)(void *, s32, s32);

    obj = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (obj != NULL) {
        (**obj)(obj, arg1, M2C_FIELD(arg0, s32 *, 4));
    }
}
