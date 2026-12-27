#include "common.h"
#include "m2c_macros.h"

/* Sets the object that receives all commands which the list does not handle itself. */
void TrapBlut_setListener(void **arg0, s32 arg1) {
    M2C_FIELD(*arg0, s32 *, 0x480) = arg1;
}
