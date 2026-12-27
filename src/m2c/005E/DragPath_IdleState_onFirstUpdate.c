#include "common.h"
#include "m2c_macros.h"

/* Notes at the beginning of the wait that the object has not reached the end of its path. */
void DragPath_IdleState_onFirstUpdate(void *arg0) {
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14), s8 *, 4) = 0;
}
