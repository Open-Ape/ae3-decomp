#include "common.h"
#include "m2c_macros.h"

M2C_UNK soundThread_step();
M2C_UNK SleepThread();

/* Main function of the sound thread: sleeps until the interrupt at the end of the picture wakes it, then does one step. */
void soundThread_run(void) {
loop_1:
    SleepThread();
    soundThread_step();
    goto loop_1;
}
