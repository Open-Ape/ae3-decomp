#include "common.h"
#include "m2c_macros.h"

M2C_UNK ScrollConsoleState_clear(s32);

/* Deletes all lines of the console. */
void ScrollConsole_clear(void *arg0) {
    ScrollConsoleState_clear(M2C_FIELD(arg0, s32 *, 0x50));
}
