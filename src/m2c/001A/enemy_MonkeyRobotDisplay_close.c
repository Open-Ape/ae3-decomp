#include "common.h"
#include "m2c_macros.h"

M2C_UNK Ipicture_close();

/* Closes both picture buffers before they are destroyed. */
void enemy_MonkeyRobotDisplay_close(s32 arg0) {
    Ipicture_close(arg0);
    Ipicture_close(arg0 + 0x18);
}
