#include "common.h"
#include "m2c_macros.h"

struct Name;

/* Counts one frame down until the transmitter of the monkey checks again whether it hangs head down. */
void MonkeyTransmitter_countDown(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) - 1);
}
