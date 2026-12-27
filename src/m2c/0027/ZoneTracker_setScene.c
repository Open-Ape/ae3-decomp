#include "common.h"
#include "m2c_macros.h"

/* Tells an object that follows its zone in which scene it is; called while a puppet or a breakable object is made. */
void ZoneTracker_setScene(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 0x30);
}
